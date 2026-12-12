module;

// ReSharper disable IdentifierTypo CppInconsistentNaming

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Weverything"

#include "dependency/lz4/origin/lib/lz4.h"
#include "dependency/lz4/origin/lib/lz4hc.h"
#include "dependency/lz4/origin/lib/lz4frame.h"

#pragma clang diagnostic pop

export module twinning.kernel.dependency.lz4;

export namespace Twinning::Kernel::Dependency::lz4 {

	using $LZ4F_dctx = LZ4F_dctx;

	using $LZ4F_preferences_t = LZ4F_preferences_t;

	inline constexpr auto $LZ4_ACCELERATION_MAX = LZ4_ACCELERATION_MAX;

	inline constexpr auto $LZ4HC_CLEVEL_MIN = LZ4HC_CLEVEL_MIN;

	inline constexpr auto $LZ4HC_CLEVEL_MAX = LZ4HC_CLEVEL_MAX;

	inline constexpr auto $LZ4_MAX_INPUT_SIZE = LZ4_MAX_INPUT_SIZE;

	inline constexpr auto $LZ4F_VERSION = LZ4F_VERSION;

	inline constexpr auto $LZ4_compressBound = LZ4_compressBound;

	inline constexpr auto $LZ4_compress_fast = LZ4_compress_fast;

	inline constexpr auto $LZ4_compress_HC = LZ4_compress_HC;

	inline constexpr auto $LZ4_decompress_safe = LZ4_decompress_safe;

	inline constexpr auto $LZ4F_isError = LZ4F_isError;

	inline constexpr auto $LZ4F_compressFrame = LZ4F_compressFrame;

	inline constexpr auto $LZ4F_compressFrameBound = LZ4F_compressFrameBound;

	inline constexpr auto $LZ4F_decompress = LZ4F_decompress;

	inline constexpr auto $LZ4F_createDecompressionContext = LZ4F_createDecompressionContext;

	inline constexpr auto $LZ4F_freeDecompressionContext = LZ4F_freeDecompressionContext;

}
