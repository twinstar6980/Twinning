module;

// ReSharper disable IdentifierTypo CppInconsistentNaming

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Weverything"

#include "dependency/bzip3/origin/include/libbz3.h"

#pragma clang diagnostic pop

export module twinning.kernel.dependency.bzip3;

export namespace Twinning::Kernel::Dependency::bzip3 {

	inline constexpr auto $BZ3_OK = BZ3_OK;

	inline constexpr auto $bz3_compress = bz3_compress;

	inline constexpr auto $bz3_decompress = bz3_decompress;

	inline constexpr auto $bz3_bound = bz3_bound;

}
