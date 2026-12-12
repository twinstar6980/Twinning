module;

// ReSharper disable IdentifierTypo CppInconsistentNaming

#if defined M_runtime_win32

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Weverything"

#include <Windows.h>

#pragma clang diagnostic pop

#endif

export module twinning.shell.dependency.runtime.win32;

#if defined M_runtime_win32

export namespace Twinning::Shell::Dependency::runtime::win32 {

	using $BOOL = BOOL;

	using $DWORD = DWORD;

	using $HANDLE = HANDLE;

	using $HMODULE = HMODULE;

	inline constexpr auto $FALSE = FALSE;

	inline auto const $GetLastError = GetLastError;

	// ----------------

	inline constexpr auto $MUI_LANGUAGE_NAME = MUI_LANGUAGE_NAME;

	inline auto const $SetProcessPreferredUILanguages = SetProcessPreferredUILanguages;

	// ----------------

	inline constexpr auto $CP_UTF8 = CP_UTF8;

	inline constexpr auto $CP_ACP = CP_ACP;

	inline constexpr auto $WC_ERR_INVALID_CHARS = WC_ERR_INVALID_CHARS;

	inline constexpr auto $MB_ERR_INVALID_CHARS = MB_ERR_INVALID_CHARS;

	inline auto const $WideCharToMultiByte = WideCharToMultiByte;

	inline auto const $MultiByteToWideChar = MultiByteToWideChar;

	// ----------------

	inline auto const $ReadFile = ReadFile;

	inline auto const $WriteFile = WriteFile;

	// ----------------

	inline constexpr auto $ENABLE_VIRTUAL_TERMINAL_INPUT = ENABLE_VIRTUAL_TERMINAL_INPUT;

	inline constexpr auto $ENABLE_VIRTUAL_TERMINAL_PROCESSING = ENABLE_VIRTUAL_TERMINAL_PROCESSING;

	inline auto const $GetConsoleMode = GetConsoleMode;

	inline auto const $SetConsoleMode = SetConsoleMode;

	inline auto const $ReadConsoleW = ReadConsoleW;

	inline auto const $WriteConsoleW = WriteConsoleW;

	// ----------------

	inline constexpr auto $STD_INPUT_HANDLE = STD_INPUT_HANDLE;

	inline constexpr auto $STD_OUTPUT_HANDLE = STD_OUTPUT_HANDLE;

	inline auto const $INVALID_HANDLE_VALUE = INVALID_HANDLE_VALUE;

	inline auto const $GetStdHandle = GetStdHandle;

	// ----------------

	inline auto const $LoadLibraryW = LoadLibraryW;

	inline auto const $FreeLibrary = FreeLibrary;

	inline auto const $GetProcAddress = GetProcAddress;

}

#endif
