module;

#include "kernel/common.hpp"

// NOTE: DEFINE
#if defined M_system_linux
#define si_status _sifields._sigchld.si_status
#endif
#if defined M_system_android
#define si_status _sifields._sigchld._status
#endif

export module twinning.kernel.utility.process.utility;
import twinning.kernel.utility.builtin;
import twinning.kernel.utility.trait;
import twinning.kernel.utility.box;
import twinning.kernel.utility.exception;
import twinning.kernel.utility.string.string;
import twinning.kernel.utility.storage.path;
import twinning.kernel.utility.storage.utility;
import twinning.kernel.utility.range.integer_range;
import twinning.kernel.utility.string.utility;
import twinning.kernel.utility.container.array.array;
import twinning.kernel.utility.container.list;
import twinning.kernel.utility.container.map;
import twinning.kernel.utility.string.basic_string;
import twinning.kernel.utility.string.basic_string_view;
import twinning.kernel.utility.container.optional;
import twinning.kernel.utility.range.algorithm;
import twinning.kernel.utility.miscellaneous.finalizer;
import twinning.kernel.utility.miscellaneous.system_native_string;
import twinning.kernel.utility.binary.binary;
import twinning.kernel.dependency.runtime.win32;
import twinning.kernel.dependency.runtime.posix;
import twinning.kernel.dependency.runtime.web;

export namespace Twinning::Kernel::Process {

	#pragma region context

	inline auto get_workspace(
	) -> Path {
		auto target = Path{};
		#if defined M_runtime_win32
		auto state_d = Dependency::runtime::win32::$DWORD{};
		state_d = Dependency::runtime::win32::$GetCurrentDirectoryW(
			0,
			nullptr
		);
		assert_test(state_d != 0);
		auto buffer = BasicString<CharacterW>{};
		buffer.resize(make_box<Size>(state_d));
		state_d = Dependency::runtime::win32::$GetCurrentDirectoryW(
			unmake_box<Dependency::runtime::win32::$DWORD>(buffer.capacity()),
			unmake_pointer_unsafe<Dependency::runtime::win32::$WCHAR>(buffer.data())
		);
		assert_test(state_d != 0);
		assert_test(state_d == unmake_box<Dependency::runtime::win32::$DWORD>(buffer.capacity() - 1_sz));
		buffer.resize(buffer.capacity() - 1_sz);
		target.parse(SystemNativeString::from_native(buffer));
		#endif
		#if defined M_runtime_posix
		auto buffer = BasicString<CharacterN>{};
		buffer.resize(256_sz);
		while (k_true) {
			auto current_result = Dependency::runtime::posix::$getcwd(
				unmake_pointer_unsafe<char>(buffer.data()),
				unmake_box<std::size_t>(buffer.capacity())
			);
			if (current_result != nullptr) {
				break;
			}
			assert_test(Dependency::runtime::posix::$errno == Dependency::runtime::posix::$ERANGE);
			buffer.resize(buffer.capacity() * 2_sz);
		}
		buffer.resize(compute_null_terminated_string_length(buffer.data(), buffer.capacity()));
		target.parse(SystemNativeString::from_native(buffer));
		#endif
		#if defined M_runtime_web
		auto buffer = BasicString<CharacterN>{};
		buffer.resize(256_sz);
		while (k_true) {
			auto current_result = Dependency::runtime::web::$getcwd(
				unmake_pointer_unsafe<char>(buffer.data()),
				unmake_box<std::size_t>(buffer.capacity())
			);
			if (current_result != nullptr) {
				break;
			}
			assert_test(Dependency::runtime::web::$errno == Dependency::runtime::web::$ERANGE);
			buffer.resize(buffer.capacity() * 2_sz);
		}
		buffer.resize(compute_null_terminated_string_length(buffer.data(), buffer.capacity()));
		target.parse(SystemNativeString::from_native(buffer));
		#endif
		return target;
	}

	inline auto get_environment(
	) -> Map<String, String> {
		auto result_list = List<String>{};
		#if defined M_runtime_win32
		auto state_b = Dependency::runtime::win32::$BOOL{};
		auto string_raw = Dependency::runtime::win32::$GetEnvironmentStringsW();
		assert_test(string_raw != nullptr);
		auto _ = make_finalizer(
			[&] {
				state_b = Dependency::runtime::win32::$FreeEnvironmentStringsW(string_raw);
				assert_test(state_b != Dependency::runtime::win32::$FALSE);
			}
		);
		for (auto element_raw = string_raw; *element_raw != L'\0'; ++element_raw) {
			auto element_pointer = make_pointer_unsafe<CharacterW>(element_raw);
			auto element_view = make_string_view_from_indeterminate(element_pointer, maximum_number_of<Size>());
			result_list.append(SystemNativeString::from_native(element_view));
			element_raw += unmake_box<std::size_t>(element_view.size());
		}
		#endif
		#if defined M_runtime_posix
		for (auto element_raw = Dependency::runtime::posix::$environ; *element_raw != nullptr; ++element_raw) {
			auto element_pointer = make_pointer_unsafe<CharacterN>(*element_raw);
			auto element_view = make_string_view_from_indeterminate(element_pointer, maximum_number_of<Size>());
			result_list.append(SystemNativeString::from_native(element_view));
		}
		#endif
		#if defined M_runtime_web
		for (auto element_raw = Dependency::runtime::web::$environ; *element_raw != nullptr; ++element_raw) {
			auto element_pointer = make_pointer_unsafe<CharacterN>(*element_raw);
			auto element_view = make_string_view_from_indeterminate(element_pointer, maximum_number_of<Size>());
			result_list.append(SystemNativeString::from_native(element_view));
		}
		#endif
		auto result = Map<String, String>{};
		for (auto & element : result_list) {
			auto splitter_position = Range::find_index(element, '='_c).get();
			auto element_key = element.head(splitter_position);
			auto element_value = element.tail(element.size() - (splitter_position + "="_sl));
			result.append(element_key, element_value);
		}
		return result;
	}

	#pragma endregion

	#pragma region child

	inline auto run_child(
		Path const &                program,
		List<String> const &        argument,
		String const &              command,
		Path const &                workspace,
		Map<String, String> const & environment,
		Path const &                input,
		Path const &                output,
		Path const &                error
	) -> IntegerU32 {
		auto result = IntegerU32{};
		assert_test(Storage::exist_file(program));
		assert_test(Storage::exist_directory(workspace));
		assert_test(Storage::exist_file(input));
		assert_test(Storage::exist_file(output));
		assert_test(Storage::exist_file(error));
		auto input_handle = std::intptr_t{-1};
		auto output_handle = std::intptr_t{-1};
		auto error_handle = std::intptr_t{-1};
		auto input_handle_finalizer = Storage::Detail::open_file(input_handle, input, k_false, k_true, k_false);
		auto output_handle_finalizer = Storage::Detail::open_file(output_handle, output, k_false, k_false, k_true);
		auto error_handle_finalizer = Storage::Detail::open_file(error_handle, error, k_false, k_false, k_true);
		#if defined M_runtime_win32
		assert_test(!command.empty());
		auto state_b = Dependency::runtime::win32::$BOOL{};
		auto state_d = Dependency::runtime::win32::$DWORD{};
		auto environment_string = String{};
		environment_string.reserve(
			Range::accumulate<Size>(
				environment,
				[](auto & element) {
					return element.key.size() + 1_sz + element.value.size() + 1_sz;
				}
			) + 1_sz
		);
		for (auto & element : environment) {
			environment_string.append_range(element.key + "="_sv + element.value);
			environment_string.append('\0'_c);
		}
		auto startup_information = Dependency::runtime::win32::$STARTUPINFOEXW{};
		startup_information.StartupInfo.cb = sizeof(Dependency::runtime::win32::$STARTUPINFOEXW);
		startup_information.StartupInfo.dwFlags = Dependency::runtime::win32::$STARTF_USESTDHANDLES;
		startup_information.StartupInfo.hStdInput = reinterpret_cast<Dependency::runtime::win32::$HANDLE>(input_handle);
		startup_information.StartupInfo.hStdOutput = reinterpret_cast<Dependency::runtime::win32::$HANDLE>(output_handle);
		startup_information.StartupInfo.hStdError = reinterpret_cast<Dependency::runtime::win32::$HANDLE>(error_handle);
		auto startup_attribute_list_size = Dependency::runtime::win32::$SIZE_T{};
		state_b = Dependency::runtime::win32::$InitializeProcThreadAttributeList(nullptr, 1, 0, &startup_attribute_list_size);
		assert_test(state_b == Dependency::runtime::win32::$FALSE);
		auto startup_attribute_list_data = Binary{make_box<Size>(startup_attribute_list_size)};
		startup_information.lpAttributeList = unmake_pointer_unsafe<AsUnmakeReference<decltype(*Dependency::runtime::win32::$LPPROC_THREAD_ATTRIBUTE_LIST{})>>(startup_attribute_list_data.data());
		state_b = Dependency::runtime::win32::$InitializeProcThreadAttributeList(startup_information.lpAttributeList, 1, 0, &startup_attribute_list_size);
		assert_test(state_b != Dependency::runtime::win32::$FALSE);
		auto startup_attribute_list_finalizer = make_finalizer(
			[&] {
				Dependency::runtime::win32::$DeleteProcThreadAttributeList(startup_information.lpAttributeList);
				startup_attribute_list_data.reset();
			}
		);
		auto inherit_handle_array = make_array<Dependency::runtime::win32::$HANDLE>(
			startup_information.StartupInfo.hStdInput,
			startup_information.StartupInfo.hStdOutput,
			startup_information.StartupInfo.hStdError
		);
		for (auto & inherit_handle : inherit_handle_array) {
			state_b = Dependency::runtime::win32::$SetHandleInformation(
				inherit_handle,
				Dependency::runtime::win32::$HANDLE_FLAG_INHERIT,
				Dependency::runtime::win32::$HANDLE_FLAG_INHERIT
			);
			assert_test(state_b != Dependency::runtime::win32::$FALSE);
		}
		state_b = Dependency::runtime::win32::$UpdateProcThreadAttribute(
			startup_information.lpAttributeList,
			0,
			Dependency::runtime::win32::$PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
			unmake_pointer(inherit_handle_array.data()),
			unmake_box<std::size_t>(inherit_handle_array.size()) * sizeof(Dependency::runtime::win32::$HANDLE),
			nullptr,
			nullptr
		);
		assert_test(state_b != Dependency::runtime::win32::$FALSE);
		auto process_information = Dependency::runtime::win32::$PROCESS_INFORMATION{};
		state_b = Dependency::runtime::win32::$CreateProcessW(
			unmake_pointer_unsafe<wchar_t>(SystemNativeString::to_native(program.emit_native(), true).data()),
			unmake_pointer_unsafe<wchar_t>(SystemNativeString::to_native(command, true).data()),
			nullptr,
			nullptr,
			Dependency::runtime::win32::$TRUE,
			Dependency::runtime::win32::$CREATE_UNICODE_ENVIRONMENT | Dependency::runtime::win32::$CREATE_NO_WINDOW | Dependency::runtime::win32::$EXTENDED_STARTUPINFO_PRESENT,
			unmake_pointer_unsafe<wchar_t>(SystemNativeString::to_native(environment_string, false).data()),
			unmake_pointer_unsafe<wchar_t>(SystemNativeString::to_native(workspace.emit_native(), true).data()),
			reinterpret_cast<Dependency::runtime::win32::$STARTUPINFOW *>(&startup_information),
			&process_information
		);
		assert_test(state_b != Dependency::runtime::win32::$FALSE);
		startup_attribute_list_finalizer.dispose();
		input_handle_finalizer.dispose();
		output_handle_finalizer.dispose();
		error_handle_finalizer.dispose();
		auto process_handle_finalizer = make_finalizer(
			[&] {
				state_b = Dependency::runtime::win32::$CloseHandle(process_information.hProcess);
				assert_test(state_b != Dependency::runtime::win32::$FALSE);
				state_b = Dependency::runtime::win32::$CloseHandle(process_information.hThread);
				assert_test(state_b != Dependency::runtime::win32::$FALSE);
			}
		);
		state_d = Dependency::runtime::win32::$WaitForSingleObject(
			process_information.hProcess,
			Dependency::runtime::win32::$INFINITE
		);
		assert_test(state_d == Dependency::runtime::win32::$WAIT_OBJECT_0);
		auto exit_code = Dependency::runtime::win32::$DWORD{};
		state_b = Dependency::runtime::win32::$GetExitCodeProcess(
			process_information.hProcess,
			&exit_code
		);
		assert_test(state_b != Dependency::runtime::win32::$FALSE);
		process_handle_finalizer.dispose();
		result = make_box<IntegerU32>(exit_code);
		#endif
		#if defined M_runtime_posix
		assert_test(!argument.empty());
		auto state_i = int{};
		auto program_string = SystemNativeString::to_native(program.emit_native(), true);
		auto argument_string = List<BasicString<CharacterN>>{};
		argument_string.reserve(argument.size());
		for (auto & element : argument) {
			argument_string.append(SystemNativeString::to_native(element, true));
		}
		auto argument_string_pointer = Array<char *>{argument_string.size() + 1_sz};
		for (auto & index : SizeRange{argument_string.size()}) {
			argument_string_pointer[index] = unmake_pointer_unsafe<char>(argument_string[index].data());
		}
		argument_string_pointer[argument_string.size()] = nullptr;
		auto environment_string = List<BasicString<CharacterN>>{};
		environment_string.reserve(environment.size());
		for (auto & element : environment) {
			environment_string.append(SystemNativeString::to_native(element.key + "="_sv + element.value, true));
		}
		auto environment_string_pointer = Array<char *>{environment_string.size() + 1_sz};
		for (auto & index : SizeRange{environment_string.size()}) {
			environment_string_pointer[index] = unmake_pointer_unsafe<char>(environment_string[index].data());
		}
		environment_string_pointer[environment_string.size()] = nullptr;
		auto workspace_string = SystemNativeString::to_native(workspace.emit_native(), true);
		auto process_identifier = Dependency::runtime::posix::$fork();
		assert_test(process_identifier != -1);
		if (process_identifier == 0) {
			try {
				state_i = Dependency::runtime::posix::$chdir(unmake_pointer_unsafe<char>(workspace_string.data()));
				assert_test(state_i != -1);
				state_i = Dependency::runtime::posix::$dup2(static_cast<int>(input_handle), Dependency::runtime::posix::$STDIN_FILENO);
				assert_test(state_i != -1);
				state_i = Dependency::runtime::posix::$dup2(static_cast<int>(output_handle), Dependency::runtime::posix::$STDOUT_FILENO);
				assert_test(state_i != -1);
				state_i = Dependency::runtime::posix::$dup2(static_cast<int>(error_handle), Dependency::runtime::posix::$STDERR_FILENO);
				assert_test(state_i != -1);
				input_handle_finalizer.dispose();
				output_handle_finalizer.dispose();
				error_handle_finalizer.dispose();
				Dependency::runtime::posix::$execve(
					unmake_pointer_unsafe<char>(program_string.data()),
					unmake_pointer_unsafe<char *>(argument_string_pointer.data()),
					unmake_pointer_unsafe<char *>(environment_string_pointer.data())
				);
			}
			catch (...) {
				Dependency::runtime::posix::$_exit(127);
			}
		}
		input_handle_finalizer.dispose();
		output_handle_finalizer.dispose();
		error_handle_finalizer.dispose();
		auto wait_information = Dependency::runtime::posix::$siginfo_t{};
		state_i = Dependency::runtime::posix::$waitid(
			Dependency::runtime::posix::$P_PID,
			static_cast<Dependency::runtime::posix::$id_t>(process_identifier),
			&wait_information,
			Dependency::runtime::posix::$WEXITED
		);
		assert_test(state_i == 0);
		result = make_box<IntegerU32>(wait_information.si_status);
		#endif
		#if defined M_runtime_web
		throw UnimplementedException{};
		#endif
		return result;
	}

	#pragma endregion

}
