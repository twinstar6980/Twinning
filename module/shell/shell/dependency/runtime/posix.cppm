module;

// ReSharper disable IdentifierTypo CppInconsistentNaming

#if defined M_runtime_posix

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Weverything"

#include <unistd.h>
#include <dlfcn.h>

#pragma clang diagnostic pop

#endif

export module twinning.shell.dependency.runtime.posix;

#if defined M_runtime_posix

export namespace Twinning::Shell::Dependency::runtime::posix {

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

}

#endif
