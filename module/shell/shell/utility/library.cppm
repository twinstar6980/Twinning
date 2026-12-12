module;

#include "shell/common.hpp"

export module twinning.shell.utility.library;
import twinning.shell.utility.system_native_string;
import twinning.shell.dependency.runtime.win32;
import twinning.shell.dependency.runtime.posix;
import twinning.shell.dependency.runtime.web;

export namespace Twinning::Shell::Library {

	#pragma region utility

	inline auto open(
		std::string_view const & path
	) -> std::intptr_t {
		auto handle = std::intptr_t{-1};
		auto error = std::optional<std::string>{};
		#if defined M_runtime_win32
		auto native_handle = Dependency::runtime::win32::$HMODULE{};
		native_handle = Dependency::runtime::win32::$LoadLibraryW(
			SystemNativeString::to_native(std::string{path} + "."s, true).data()
		);
		if (native_handle != nullptr) {
			handle = reinterpret_cast<std::intptr_t>(native_handle);
		}
		else {
			auto native_error = Dependency::runtime::win32::$GetLastError();
			error.emplace(std::format("{}", native_error));
		}
		#endif
		#if defined M_runtime_posix
		auto native_handle = std::add_pointer_t<void>{};
		native_handle = Dependency::runtime::posix::$dlopen(
			SystemNativeString::to_native(path, true).data(),
			Dependency::runtime::posix::$RTLD_LAZY | Dependency::runtime::posix::$RTLD_LOCAL
		);
		if (native_handle != nullptr) {
			handle = reinterpret_cast<std::intptr_t>(native_handle);
		}
		else {
			auto native_error = Dependency::runtime::posix::$dlerror();
			error.emplace(std::format("{}", native_error));
		}
		#endif
		#if defined M_runtime_web
		auto native_handle = std::add_pointer_t<void>{};
		native_handle = Dependency::runtime::web::$dlopen(
			SystemNativeString::to_native(path, true).data(),
			Dependency::runtime::web::$RTLD_LAZY | Dependency::runtime::web::$RTLD_LOCAL
		);
		if (native_handle != nullptr) {
			handle = reinterpret_cast<std::intptr_t>(native_handle);
		}
		else {
			auto native_error = Dependency::runtime::web::$dlerror();
			error.emplace(std::format("{}", native_error));
		}
		#endif
		if (error.has_value()) {
			throw std::runtime_error{std::format("Exception: could not open library '{}', {}"sv, path, error.value())};
		}
		return handle;
	}

	inline auto close(
		std::intptr_t const & handle
	) -> void {
		auto state = bool{};
		#if defined M_runtime_win32
		auto native_handle = reinterpret_cast<Dependency::runtime::win32::$HMODULE>(handle);
		state = Dependency::runtime::win32::$FreeLibrary(
			native_handle
		) != Dependency::runtime::win32::$FALSE;
		#endif
		#if defined M_runtime_posix
		auto native_handle = reinterpret_cast<std::add_pointer_t<void>>(handle);
		state = Dependency::runtime::posix::$dlclose(
			native_handle
		) == 0;
		#endif
		#if defined M_runtime_web
		auto native_handle = reinterpret_cast<std::add_pointer_t<void>>(handle);
		state = Dependency::runtime::web::$dlclose(
			native_handle
		) == 0;
		#endif
		if (state == false) {
			throw std::runtime_error{std::format("Exception: could not close library"sv)};
		}
		return;
	}

	// ----------------

	template <typename TSymbol>
	inline auto lookup(
		std::intptr_t const &    handle,
		std::string_view const & name
	) -> TSymbol * {
		auto symbol = std::add_pointer_t<void>{};
		#if defined M_runtime_win32
		auto native_handle = reinterpret_cast<Dependency::runtime::win32::$HMODULE>(handle);
		symbol = reinterpret_cast<void *>(Dependency::runtime::win32::$GetProcAddress(
			native_handle,
			SystemNativeString::to_generic(name, true).data()
		));
		#endif
		#if defined M_runtime_posix
		auto native_handle = reinterpret_cast<std::add_pointer_t<void>>(handle);
		symbol = Dependency::runtime::posix::$dlsym(
			native_handle,
			SystemNativeString::to_generic(name, true).data()
		);
		#endif
		#if defined M_runtime_web
		auto native_handle = reinterpret_cast<std::add_pointer_t<void>>(handle);
		symbol = Dependency::runtime::web::$dlsym(
			native_handle,
			SystemNativeString::to_generic(name, true).data()
		);
		#endif
		if (symbol == nullptr) {
			throw std::runtime_error{std::format("Exception: could not lookup symbol '{}'"sv, name)};
		}
		return static_cast<TSymbol *>(symbol);
	}

	#pragma endregion

}
