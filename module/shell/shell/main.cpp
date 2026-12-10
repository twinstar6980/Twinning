// twinning.shell.main

#include "shell/common.hpp"

import twinning.shell.main_console;

#pragma region main

#if defined M_runtime_win32
auto wmain(
	int       argc,
	wchar_t * argv[]
)
#endif
#if defined M_runtime_posix
auto main(
	int    argc,
	char * argv[]
)
#endif
#if defined M_runtime_web
auto main(
	int    argc,
	char * argv[]
)
#endif
	-> int {
	#if defined M_kernel_test_statement
	M_kernel_test_statement
	#endif
	return Twinning::Shell::MainConsole::instance().run(
		argc,
		reinterpret_cast<void * *>(argv),
		#if defined M_kernel_library_symbol
		M_kernel_library_symbol
		#else
		nullptr
		#endif
	);
}

#pragma endregion
