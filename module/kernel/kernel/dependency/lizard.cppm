module;

// ReSharper disable IdentifierTypo CppInconsistentNaming

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Weverything"

#include "dependency/lizard/origin/lib/lizard_compress.h"
#include "dependency/lizard/origin/lib/lizard_decompress.h"

#pragma clang diagnostic pop

export module twinning.kernel.dependency.lizard;

export namespace Twinning::Kernel::Dependency::lizard {

	using $int = int;

	inline constexpr auto $LIZARD_MIN_CLEVEL = LIZARD_MIN_CLEVEL;

	inline constexpr auto $LIZARD_MAX_CLEVEL = LIZARD_MAX_CLEVEL;

	inline constexpr auto $LIZARD_DEFAULT_CLEVEL = LIZARD_DEFAULT_CLEVEL;

	inline constexpr auto $Lizard_compress = Lizard_compress;

	inline constexpr auto $Lizard_compressBound = Lizard_compressBound;

	inline constexpr auto $Lizard_decompress_safe = Lizard_decompress_safe;

}
