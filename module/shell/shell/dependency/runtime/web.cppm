module;

// ReSharper disable IdentifierTypo CppInconsistentNaming

#if defined M_runtime_web

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Weverything"

#include <unistd.h>
#include <dlfcn.h>
#include <sys/stat.h>
#include <emscripten/wasmfs.h>

#pragma clang diagnostic pop

#endif

export module twinning.shell.dependency.runtime.web;

#if defined M_runtime_web

export namespace Twinning::Shell::Dependency::runtime::web {

	using $ssize_t = ssize_t;

	// ----------------

	inline constexpr auto $read = read;

	inline constexpr auto $write = write;

	// ----------------

	inline constexpr auto $STDIN_FILENO = STDIN_FILENO;

	inline constexpr auto $STDOUT_FILENO = STDOUT_FILENO;

	inline constexpr auto $isatty = isatty;

	// ----------------

	inline constexpr auto $RTLD_LAZY = RTLD_LAZY;

	inline constexpr auto $RTLD_LOCAL = RTLD_LOCAL;

	inline constexpr auto $dlopen = dlopen;

	inline constexpr auto $dlclose = dlclose;

	inline constexpr auto $dlsym = dlsym;

	inline constexpr auto $dlerror = dlerror;

	// ----------------

	inline constexpr auto $chmod = chmod;

	// ----------------

	inline constexpr auto $wasmfs_create_memory_backend = wasmfs_create_memory_backend;

}

#endif
