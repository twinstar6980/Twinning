module;

#include "kernel/common.hpp"

export module twinning.kernel.utility.storage.utility;
import twinning.kernel.utility.builtin;
import twinning.kernel.utility.trait;
import twinning.kernel.utility.box;
import twinning.kernel.utility.exception;
import twinning.kernel.utility.storage.path;
import twinning.kernel.utility.miscellaneous.finalizer;
import twinning.kernel.utility.binary.binary;
import twinning.kernel.utility.string.utility;
import twinning.kernel.utility.string.basic_string_view;
import twinning.kernel.utility.string.basic_string;
import twinning.kernel.utility.string.string;
import twinning.kernel.utility.container.optional;
import twinning.kernel.utility.container.list;
import twinning.kernel.utility.range.integer_range;
import twinning.kernel.utility.math.utility;
import twinning.kernel.utility.miscellaneous.system_native_string;
import twinning.kernel.dependency.runtime.win32;
import twinning.kernel.dependency.runtime.posix;
import twinning.kernel.dependency.runtime.web;

export namespace Twinning::Kernel::Storage {

	#pragma region declaration

	inline auto create_link(
		Path const &    target,
		Path const &    referent,
		Boolean const & is_directory
	) -> Void;

	inline auto resolve_link(
		Path const & target
	) -> Path;

	inline auto exist_directory(
		Path const & target
	) -> Boolean;

	inline auto create_directory(
		Path const & target
	) -> Void;

	#pragma endregion

	#pragma region detail

	namespace Detail {

		#pragma region path

		inline auto emit_path(
			Path const & value
		) -> std::filesystem::path {
			auto value_string = value.emit_native();
			assert_test(is_safe_null_terminated_string(value_string.as_view()));
			return std::filesystem::path{unsafe_cast<std::u8string_view>(to_std_string_view(value_string))};
		}

		#pragma endregion

		#pragma region type

		M_enumeration(
			M_wrap(FileType),
			M_wrap(
				none,
				link,
				file,
				directory,
				other,
			),
		);

		// ----------------

		inline auto resolve_type(
			std::filesystem::file_type const & type
		) -> FileType {
			auto result = FileType{};
			switch (type) {
				case std::filesystem::file_type::not_found: {
					result = FileType::Constant::none();
					break;
				}
				case std::filesystem::file_type::symlink: {
					result = FileType::Constant::link();
					break;
				}
				case std::filesystem::file_type::regular: {
					result = FileType::Constant::file();
					break;
				}
				case std::filesystem::file_type::directory: {
					result = FileType::Constant::directory();
					break;
				}
				default: {
					result = FileType::Constant::other();
					break;
				}
			}
			return result;
		}

		inline auto resolve_type(
			Path const &    target,
			Boolean const & follow_link
		) -> FileType {
			auto status = !follow_link ? std::filesystem::symlink_status(emit_path(target)) : std::filesystem::status(emit_path(target));
			return resolve_type(status.type());
		}

		#pragma endregion

		#pragma region file

		inline auto open_file(
			std::intptr_t & handle,
			Path const &    path,
			Boolean const & mode_create,
			Boolean const & mode_read,
			Boolean const & mode_write
		) -> auto {
			assert_test(mode_read || mode_write);
			#if defined M_runtime_win32
			auto native_handle = Dependency::runtime::win32::$CreateFileW(
				unmake_pointer_unsafe<wchar_t>(SystemNativeString::to_native(path.emit_native(), true).data()),
				(!mode_read ? 0 : Dependency::runtime::win32::$GENERIC_READ) | (!mode_write ? 0 : Dependency::runtime::win32::$GENERIC_WRITE),
				Dependency::runtime::win32::$FILE_SHARE_READ | Dependency::runtime::win32::$FILE_SHARE_WRITE | Dependency::runtime::win32::$FILE_SHARE_DELETE,
				nullptr,
				!mode_create ? Dependency::runtime::win32::$OPEN_EXISTING : Dependency::runtime::win32::$CREATE_NEW,
				Dependency::runtime::win32::$FILE_ATTRIBUTE_NORMAL,
				nullptr
			);
			assert_test(native_handle != Dependency::runtime::win32::$INVALID_HANDLE_VALUE);
			handle = reinterpret_cast<std::intptr_t>(native_handle);
			return make_finalizer(
				[native_handle] {
					auto state_b = Dependency::runtime::win32::$BOOL{};
					state_b = Dependency::runtime::win32::$CloseHandle(native_handle);
					assert_test(state_b != Dependency::runtime::win32::$FALSE);
				}
			);
			#endif
			#if defined M_runtime_posix
			auto flag = int{};
			if (mode_read && !mode_write) {
				flag |= Dependency::runtime::posix::$O_RDONLY;
			}
			if (!mode_read && mode_write) {
				flag |= Dependency::runtime::posix::$O_WRONLY;
			}
			if (mode_read && mode_write) {
				flag |= Dependency::runtime::posix::$O_RDWR;
			}
			if (mode_create) {
				flag |= Dependency::runtime::posix::$O_CREAT | Dependency::runtime::posix::$O_EXCL;
			}
			auto native_handle = Dependency::runtime::posix::$open(
				unmake_pointer_unsafe<char>(SystemNativeString::to_native(path.emit_native(), true).data()),
				flag,
				0644
			);
			assert_test(native_handle != -1);
			handle = static_cast<std::intptr_t>(native_handle);
			return make_finalizer(
				[native_handle] {
					auto state_i = int{};
					state_i = Dependency::runtime::posix::$close(native_handle);
					assert_test(state_i != -1);
				}
			);
			#endif
			#if defined M_runtime_web
			auto flag = int{};
			if (mode_read && !mode_write) {
				flag |= Dependency::runtime::web::$O_RDONLY;
			}
			if (!mode_read && mode_write) {
				flag |= Dependency::runtime::web::$O_WRONLY;
			}
			if (mode_read && mode_write) {
				flag |= Dependency::runtime::web::$O_RDWR;
			}
			if (mode_create) {
				flag |= Dependency::runtime::web::$O_CREAT | Dependency::runtime::web::$O_EXCL;
			}
			auto native_handle = Dependency::runtime::web::$open(
				unmake_pointer_unsafe<char>(SystemNativeString::to_native(path.emit_native(), true).data()),
				flag,
				0644
			);
			assert_test(native_handle != -1);
			handle = static_cast<std::intptr_t>(native_handle);
			return make_finalizer(
				[native_handle] {
					auto state_i = int{};
					state_i = Dependency::runtime::web::$close(native_handle);
					assert_test(state_i != -1);
				}
			);
			#endif
		}

		inline auto seek_file(
			std::intptr_t const & handle,
			Size const &          position
		) -> Void {
			#if defined M_runtime_win32
			auto state_b = Dependency::runtime::win32::$BOOL{};
			auto native_handle = reinterpret_cast<Dependency::runtime::win32::$HANDLE>(handle);
			state_b = Dependency::runtime::win32::$SetFilePointerEx(
				native_handle,
				Dependency::runtime::win32::$LARGE_INTEGER{
					.QuadPart = unmake_box<Dependency::runtime::win32::$LONGLONG>(position),
				},
				nullptr,
				Dependency::runtime::win32::$FILE_BEGIN
			);
			assert_test(state_b != Dependency::runtime::win32::$FALSE);
			#endif
			#if defined M_runtime_posix
			auto state_o = Dependency::runtime::posix::$off_t{};
			auto native_handle = static_cast<int>(handle);
			state_o = Dependency::runtime::posix::$lseek(
				native_handle,
				unmake_box<Dependency::runtime::posix::$off_t>(position),
				Dependency::runtime::posix::$SEEK_SET
			);
			assert_test(state_o != static_cast<Dependency::runtime::posix::$off_t>(-1));
			#endif
			#if defined M_runtime_web
			auto state_o = Dependency::runtime::web::$off_t{};
			auto native_handle = static_cast<int>(handle);
			state_o = Dependency::runtime::web::$lseek(
				native_handle,
				unmake_box<Dependency::runtime::web::$off_t>(position),
				Dependency::runtime::web::$SEEK_SET
			);
			assert_test(state_o != static_cast<Dependency::runtime::web::$off_t>(-1));
			#endif
			return;
		}

		// ----------------

		inline auto size_file(
			std::intptr_t const & handle
		) -> Size {
			auto result = Size{};
			#if defined M_runtime_win32
			auto state_b = Dependency::runtime::win32::$BOOL{};
			auto native_handle = reinterpret_cast<Dependency::runtime::win32::$HANDLE>(handle);
			auto native_position = Dependency::runtime::win32::$LARGE_INTEGER{};
			state_b = Dependency::runtime::win32::$GetFileSizeEx(
				native_handle,
				&native_position
			);
			assert_test(state_b != Dependency::runtime::win32::$FALSE);
			result = make_box<Size>(native_position.QuadPart);
			#endif
			#if defined M_runtime_posix
			auto state_i = int{};
			auto native_handle = static_cast<int>(handle);
			auto native_stat = Dependency::runtime::posix::$stat{};
			state_i = Dependency::runtime::posix::$fstat(
				native_handle,
				&native_stat
			);
			assert_test(state_i != -1);
			result = make_box<Size>(native_stat.st_size);
			#endif
			#if defined M_runtime_web
			auto state_i = int{};
			auto native_handle = static_cast<int>(handle);
			auto native_stat = Dependency::runtime::web::$stat{};
			state_i = Dependency::runtime::web::$fstat(
				native_handle,
				&native_stat
			);
			assert_test(state_i != -1);
			result = make_box<Size>(native_stat.st_size);
			#endif
			return result;
		}

		inline auto resize_file(
			std::intptr_t const & handle,
			Size const &          size
		) -> Void {
			#if defined M_runtime_win32
			auto state_b = Dependency::runtime::win32::$BOOL{};
			seek_file(handle, size);
			auto native_handle = reinterpret_cast<Dependency::runtime::win32::$HANDLE>(handle);
			state_b = Dependency::runtime::win32::$SetEndOfFile(
				native_handle
			);
			assert_test(state_b != Dependency::runtime::win32::$FALSE);
			#endif
			#if defined M_runtime_posix
			auto state_i = int{};
			auto native_handle = static_cast<int>(handle);
			state_i = Dependency::runtime::posix::$ftruncate(
				native_handle,
				unmake_box<Dependency::runtime::posix::$off_t>(size)
			);
			assert_test(state_i != -1);
			#endif
			#if defined M_runtime_web
			auto state_i = int{};
			auto native_handle = static_cast<int>(handle);
			state_i = Dependency::runtime::web::$ftruncate(
				native_handle,
				unmake_box<Dependency::runtime::web::$off_t>(size)
			);
			assert_test(state_i != -1);
			#endif
			return;
		}

		// ----------------

		inline auto read_file(
			std::intptr_t const &      handle,
			VariableBinaryView const & data
		) -> Void {
			#if defined M_runtime_win32
			auto state_b = Dependency::runtime::win32::$BOOL{};
			auto native_handle = reinterpret_cast<Dependency::runtime::win32::$HANDLE>(handle);
			auto current_position = 0_sz;
			while (current_position != data.size()) {
				auto current_count = Math::minimum(0x40000000_sz, data.size() - current_position);
				auto current_count_actual = Dependency::runtime::win32::$DWORD{};
				state_b = Dependency::runtime::win32::$ReadFile(
					native_handle,
					unmake_pointer_unsafe<void>(data.data() + current_position),
					unmake_box<Dependency::runtime::win32::$DWORD>(current_count),
					&current_count_actual,
					nullptr
				);
				assert_test(state_b != Dependency::runtime::win32::$FALSE);
				assert_test(make_box<Size>(current_count_actual) == current_count);
				current_position += current_count;
			}
			#endif
			#if defined M_runtime_posix
			auto native_handle = static_cast<int>(handle);
			auto current_position = 0_sz;
			while (current_position != data.size()) {
				auto current_count = Math::minimum(0x40000000_sz, data.size() - current_position);
				auto current_count_actual = Dependency::runtime::posix::$ssize_t{};
				current_count_actual = Dependency::runtime::posix::$read(
					native_handle,
					unmake_pointer_unsafe<void>(data.data() + current_position),
					unmake_box<std::size_t>(current_count)
				);
				assert_test(current_count_actual != -1z);
				assert_test(make_box<Size>(current_count_actual) == current_count);
				current_position += current_count;
			}
			#endif
			#if defined M_runtime_web
			auto native_handle = static_cast<int>(handle);
			auto current_position = 0_sz;
			while (current_position != data.size()) {
				auto current_count = Math::minimum(0x40000000_sz, data.size() - current_position);
				auto current_count_actual = Dependency::runtime::web::$ssize_t{};
				current_count_actual = Dependency::runtime::web::$read(
					native_handle,
					unmake_pointer_unsafe<void>(data.data() + current_position),
					unmake_box<std::size_t>(current_count)
				);
				assert_test(current_count_actual != -1z);
				assert_test(make_box<Size>(current_count_actual) == current_count);
				current_position += current_count;
			}
			#endif
			return;
		}

		inline auto write_file(
			std::intptr_t const &      handle,
			ConstantBinaryView const & data
		) -> Void {
			#if defined M_runtime_win32
			auto state_b = Dependency::runtime::win32::$BOOL{};
			auto native_handle = reinterpret_cast<Dependency::runtime::win32::$HANDLE>(handle);
			auto current_position = 0_sz;
			while (current_position != data.size()) {
				auto current_count = Math::minimum(0x40000000_sz, data.size() - current_position);
				auto current_count_actual = Dependency::runtime::win32::$DWORD{};
				state_b = Dependency::runtime::win32::$WriteFile(
					native_handle,
					unmake_pointer_unsafe<void>(data.data() + current_position),
					unmake_box<Dependency::runtime::win32::$DWORD>(current_count),
					&current_count_actual,
					nullptr
				);
				assert_test(state_b != Dependency::runtime::win32::$FALSE);
				assert_test(make_box<Size>(current_count_actual) == current_count);
				current_position += current_count;
			}
			#endif
			#if defined M_runtime_posix
			auto native_handle = static_cast<int>(handle);
			auto current_position = 0_sz;
			while (current_position != data.size()) {
				auto current_count = Math::minimum(0x40000000_sz, data.size() - current_position);
				auto current_count_actual = Dependency::runtime::posix::$ssize_t{};
				current_count_actual = Dependency::runtime::posix::$write(
					native_handle,
					unmake_pointer_unsafe<void>(data.data() + current_position),
					unmake_box<std::size_t>(current_count)
				);
				assert_test(current_count_actual != -1z);
				assert_test(make_box<Size>(current_count_actual) == current_count);
				current_position += current_count;
			}
			#endif
			#if defined M_runtime_web
			auto native_handle = static_cast<int>(handle);
			auto current_position = 0_sz;
			while (current_position != data.size()) {
				auto current_count = Math::minimum(0x40000000_sz, data.size() - current_position);
				auto current_count_actual = Dependency::runtime::web::$ssize_t{};
				current_count_actual = Dependency::runtime::web::$write(
					native_handle,
					unmake_pointer_unsafe<void>(data.data() + current_position),
					unmake_box<std::size_t>(current_count)
				);
				assert_test(current_count_actual != -1z);
				assert_test(make_box<Size>(current_count_actual) == current_count);
				current_position += current_count;
			}
			#endif
			return;
		}

		#pragma endregion

	}

	#pragma endregion

	#pragma region basic

	inline auto exist(
		Path const & target
	) -> Boolean {
		if (target.type() != PathType::Constant::absolute()) {
			return k_false;
		}
		auto type = Detail::resolve_type(target, false);
		return type != Detail::FileType::Constant::none();
	}

	inline auto copy(
		Path const &    target,
		Path const &    placement,
		Boolean const & follow_link
	) -> Void {
		assert_test(exist(target));
		assert_test(!exist(placement));
		auto placement_parent = placement.parent();
		if (placement_parent.has() && !exist_directory(placement_parent.get())) {
			create_directory(placement_parent.get());
		}
		auto type = Detail::resolve_type(target, false);
		if (follow_link && type == Detail::FileType::Constant::link()) {
			auto referent_type = Detail::resolve_type(target, true);
			if (referent_type != Detail::FileType::Constant::none()) {
				type = referent_type;
			}
		}
		if (type == Detail::FileType::Constant::link()) {
			auto referent = resolve_link(target);
			auto is_directory = Boolean{};
			#if defined M_runtime_win32
			auto attribute = Dependency::runtime::win32::$GetFileAttributesW(
				unmake_pointer_unsafe<wchar_t>(SystemNativeString::to_native(target.emit_native(), true).data())
			);
			is_directory = attribute != Dependency::runtime::win32::$INVALID_FILE_ATTRIBUTES && (attribute & Dependency::runtime::win32::$FILE_ATTRIBUTE_DIRECTORY) != 0;
			#endif
			#if defined M_runtime_posix
			is_directory = k_false;
			#endif
			#if defined M_runtime_web
			is_directory = k_false;
			#endif
			create_link(placement, referent, is_directory);
		}
		else if (type == Detail::FileType::Constant::file()) {
			std::filesystem::copy_file(Detail::emit_path(target), Detail::emit_path(placement));
		}
		else if (type == Detail::FileType::Constant::directory()) {
			create_directory(placement);
			for (auto & item : std::filesystem::directory_iterator{Detail::emit_path(target), std::filesystem::directory_options::none}) {
				auto item_name = from_std_string(unsafe_cast<std::string>(item.path().filename().generic_u8string()));
				copy(target.join(item_name), placement.join(item_name), follow_link);
			}
		}
		else {
			throw UnsupportedException();
		}
		return;
	}

	inline auto rename(
		Path const & target,
		Path const & placement
	) -> Void {
		assert_test(exist(target));
		assert_test(!exist(placement));
		auto placement_parent = placement.parent();
		if (placement_parent.has() && !exist_directory(placement_parent.get())) {
			create_directory(placement_parent.get());
		}
		auto type = Detail::resolve_type(target, false);
		if (type == Detail::FileType::Constant::link()) {
			std::filesystem::rename(Detail::emit_path(target), Detail::emit_path(placement));
		}
		else if (type == Detail::FileType::Constant::file()) {
			std::filesystem::rename(Detail::emit_path(target), Detail::emit_path(placement));
		}
		else if (type == Detail::FileType::Constant::directory()) {
			std::filesystem::rename(Detail::emit_path(target), Detail::emit_path(placement));
		}
		else {
			throw UnsupportedException();
		}
		return;
	}

	inline auto remove(
		Path const & target
	) -> Void {
		assert_test(exist(target));
		auto type = Detail::resolve_type(target, false);
		if (type == Detail::FileType::Constant::link()) {
			std::filesystem::remove_all(Detail::emit_path(target));
		}
		else if (type == Detail::FileType::Constant::file()) {
			std::filesystem::remove_all(Detail::emit_path(target));
		}
		else if (type == Detail::FileType::Constant::directory()) {
			std::filesystem::remove_all(Detail::emit_path(target));
		}
		else {
			throw UnsupportedException();
		}
		return;
	}

	#pragma endregion

	#pragma region link

	inline auto exist_link(
		Path const & target
	) -> Boolean {
		if (target.type() != PathType::Constant::absolute()) {
			return k_false;
		}
		auto type = Detail::resolve_type(target, false);
		return type == Detail::FileType::Constant::link();
	}

	inline auto create_link(
		Path const &    target,
		Path const &    referent,
		Boolean const & is_directory
	) -> Void {
		assert_test(!exist(target));
		auto target_parent = target.parent();
		if (target_parent.has() && !exist_directory(target_parent.get())) {
			create_directory(target_parent.get());
		}
		if (!is_directory) {
			std::filesystem::create_symlink(Detail::emit_path(referent), Detail::emit_path(target));
		}
		else {
			std::filesystem::create_directory_symlink(Detail::emit_path(referent), Detail::emit_path(target));
		}
		return;
	}

	inline auto resolve_link(
		Path const & target
	) -> Path {
		assert_test(exist_link(target));
		auto referent = std::filesystem::read_symlink(Detail::emit_path(target));
		return Path{from_std_string(unsafe_cast<std::string>(referent.generic_u8string()))};
	}

	#pragma endregion

	#pragma region file

	inline auto exist_file(
		Path const & target
	) -> Boolean {
		if (target.type() != PathType::Constant::absolute()) {
			return k_false;
		}
		auto type = Detail::resolve_type(target, true);
		return type == Detail::FileType::Constant::file();
	}

	inline auto create_file(
		Path const & target
	) -> Void {
		assert_test(!exist(target));
		auto target_parent = target.parent();
		if (target_parent.has() && !exist_directory(target_parent.get())) {
			create_directory(target_parent.get());
		}
		auto handle = std::intptr_t{-1};
		auto _ = Detail::open_file(handle, target, k_true, k_true, k_true);
		return;
	}

	// ----------------

	inline auto size_file(
		Path const & target
	) -> Size {
		assert_test(exist_file(target));
		auto handle = std::intptr_t{-1};
		auto _ = Detail::open_file(handle, target, k_false, k_true, k_false);
		return Detail::size_file(handle);
	}

	inline auto resize_file(
		Path const & target,
		Size const & size
	) -> Void {
		assert_test(exist_file(target));
		auto handle = std::intptr_t{-1};
		auto _ = Detail::open_file(handle, target, k_false, k_false, k_true);
		Detail::resize_file(handle, size);
		return;
	}

	// ----------------

	inline auto read_file(
		Path const &               target,
		Size const &               offset,
		VariableBinaryView const & data
	) -> Void {
		assert_test(exist_file(target));
		auto handle = std::intptr_t{-1};
		auto _ = Detail::open_file(handle, target, k_false, k_true, k_false);
		auto capacity = Detail::size_file(handle);
		assert_test(capacity >= offset + data.size());
		Detail::seek_file(handle, offset);
		Detail::read_file(handle, data);
		return;
	}

	inline auto write_file(
		Path const &               target,
		Size const &               offset,
		ConstantBinaryView const & data
	) -> Void {
		assert_test(exist_file(target));
		auto handle = std::intptr_t{-1};
		auto _ = Detail::open_file(handle, target, k_false, k_false, k_true);
		auto capacity = Detail::size_file(handle);
		assert_test(capacity >= offset + data.size());
		Detail::seek_file(handle, offset);
		Detail::write_file(handle, data);
		return;
	}

	#pragma endregion

	#pragma region directory

	inline auto exist_directory(
		Path const & target
	) -> Boolean {
		if (target.type() != PathType::Constant::absolute()) {
			return k_false;
		}
		auto type = Detail::resolve_type(target, true);
		return type == Detail::FileType::Constant::directory();
	}

	inline auto create_directory(
		Path const & target
	) -> Void {
		assert_test(!exist(target));
		std::filesystem::create_directories(Detail::emit_path(target));
		return;
	}

	// ----------------

	inline auto list_directory(
		Path const &           target,
		Optional<Size> const & depth,
		Boolean const &        follow_link,
		Boolean const &        allow_link,
		Boolean const &        allow_file,
		Boolean const &        allow_directory
	) -> List<Path> {
		assert_test(exist_directory(target));
		auto result_count = 0_sz;
		[&](
				this auto && self,
				Path const & current_target,
				Size const & current_depth
			) -> Void {
				if (!depth.has() || current_depth < depth.get()) {
					for (auto & item : std::filesystem::directory_iterator{Detail::emit_path(current_target), std::filesystem::directory_options::none}) {
						auto item_type = Detail::resolve_type(item.symlink_status().type());
						auto item_name = from_std_string(unsafe_cast<std::string>(item.path().filename().generic_u8string()));
						if (follow_link && item_type == Detail::FileType::Constant::link()) {
							auto referent_type = Detail::resolve_type(item.status().type());
							if (referent_type != Detail::FileType::Constant::none()) {
								item_type = referent_type;
							}
						}
						if (allow_link && item_type == Detail::FileType::Constant::link()) {
							++result_count;
						}
						if (allow_file && item_type == Detail::FileType::Constant::file()) {
							++result_count;
						}
						if (allow_directory && item_type == Detail::FileType::Constant::directory()) {
							++result_count;
						}
						if (item_type == Detail::FileType::Constant::directory()) {
							self(current_target.join(item_name), current_depth + 1_sz);
						}
					}
				}
				return;
			}(target, 0_sz);
		auto result = List<Path>{};
		result.reserve(result_count);
		[&](
				this auto && self,
				Path const & current_target,
				Path const & current_item,
				Size const & current_depth
			) -> Void {
				if (!depth.has() || current_depth < depth.get()) {
					for (auto & item : std::filesystem::directory_iterator{Detail::emit_path(current_target), std::filesystem::directory_options::none}) {
						auto item_type = Detail::resolve_type(item.symlink_status().type());
						auto item_name = from_std_string(unsafe_cast<std::string>(item.path().filename().generic_u8string()));
						auto item_path = current_item.join(item_name);
						if (follow_link && item_type == Detail::FileType::Constant::link()) {
							auto referent_type = Detail::resolve_type(item.status().type());
							if (referent_type != Detail::FileType::Constant::none()) {
								item_type = referent_type;
							}
						}
						if (allow_link && item_type == Detail::FileType::Constant::link()) {
							result.append(item_path);
						}
						if (allow_file && item_type == Detail::FileType::Constant::file()) {
							result.append(item_path);
						}
						if (allow_directory && item_type == Detail::FileType::Constant::directory()) {
							result.append(item_path);
						}
						if (item_type == Detail::FileType::Constant::directory()) {
							self(current_target.join(item_name), item_path, current_depth + 1_sz);
						}
					}
				}
				return;
			}(target, Path{PathType::Constant::detached()}, 0_sz);
		return result;
	}

	#pragma endregion

}
