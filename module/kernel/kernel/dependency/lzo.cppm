module;

// ReSharper disable IdentifierTypo CppInconsistentNaming

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Weverything"

#include "dependency/lzo/origin/include/lzo/lzo1.h"
#include "dependency/lzo/origin/include/lzo/lzo1a.h"
#include "dependency/lzo/origin/include/lzo/lzo1b.h"
#include "dependency/lzo/origin/include/lzo/lzo1c.h"
#include "dependency/lzo/origin/include/lzo/lzo1f.h"
#include "dependency/lzo/origin/include/lzo/lzo1x.h"
#include "dependency/lzo/origin/include/lzo/lzo1y.h"
#include "dependency/lzo/origin/include/lzo/lzo1z.h"
#include "dependency/lzo/origin/include/lzo/lzo2a.h"

#pragma clang diagnostic pop

export module twinning.kernel.dependency.lzo;

export namespace Twinning::Kernel::Dependency::lzo {

	#pragma clang diagnostic push
	#pragma clang diagnostic ignored "-Wold-style-cast"

	using $lzo_byte = lzo_byte;

	using $lzo_bytep = lzo_bytep;

	using $lzo_bytep_const = const lzo_bytep;

	using $lzo_uint = lzo_uint;

	using $lzo_uint32_t = lzo_uint32_t;

	using $lzo_uintp = lzo_uintp;

	using $lzo_voidp = lzo_voidp;

	using $lzo_callback_p = lzo_callback_p;

	inline constexpr auto $lzo1_decompress = lzo1_decompress;

	inline constexpr auto $lzo1_compress = lzo1_compress;

	inline constexpr auto $LZO1_MEM_COMPRESS = LZO1_MEM_COMPRESS;

	inline constexpr auto $lzo1_99_compress = lzo1_99_compress;

	inline constexpr auto $LZO1_99_MEM_COMPRESS = LZO1_99_MEM_COMPRESS;

	inline constexpr auto $lzo1a_decompress = lzo1a_decompress;

	inline constexpr auto $lzo1a_compress = lzo1a_compress;

	inline constexpr auto $LZO1A_MEM_COMPRESS = LZO1A_MEM_COMPRESS;

	inline constexpr auto $lzo1a_99_compress = lzo1a_99_compress;

	inline constexpr auto $LZO1A_99_MEM_COMPRESS = LZO1A_99_MEM_COMPRESS;

	inline constexpr auto $lzo1b_decompress_safe = lzo1b_decompress_safe;

	inline constexpr auto $lzo1b_compress = lzo1b_compress;

	inline constexpr auto $LZO1B_MEM_COMPRESS = LZO1B_MEM_COMPRESS;

	inline constexpr auto $lzo1b_99_compress = lzo1b_99_compress;

	inline constexpr auto $LZO1B_99_MEM_COMPRESS = LZO1B_99_MEM_COMPRESS;

	inline constexpr auto $lzo1b_999_compress = lzo1b_999_compress;

	inline constexpr auto $LZO1B_999_MEM_COMPRESS = LZO1B_999_MEM_COMPRESS;

	inline constexpr auto $lzo1c_decompress_safe = lzo1c_decompress_safe;

	inline constexpr auto $lzo1c_compress = lzo1c_compress;

	inline constexpr auto $LZO1C_MEM_COMPRESS = LZO1C_MEM_COMPRESS;

	inline constexpr auto $lzo1c_99_compress = lzo1c_99_compress;

	inline constexpr auto $LZO1C_99_MEM_COMPRESS = LZO1C_99_MEM_COMPRESS;

	inline constexpr auto $lzo1c_999_compress = lzo1c_999_compress;

	inline constexpr auto $LZO1C_999_MEM_COMPRESS = LZO1C_999_MEM_COMPRESS;

	inline constexpr auto $lzo1f_decompress_safe = lzo1f_decompress_safe;

	inline constexpr auto $lzo1f_1_compress = lzo1f_1_compress;

	inline constexpr auto $LZO1F_MEM_COMPRESS = LZO1F_MEM_COMPRESS;

	inline constexpr auto $lzo1f_999_compress = lzo1f_999_compress;

	inline constexpr auto $LZO1F_999_MEM_COMPRESS = LZO1F_999_MEM_COMPRESS;

	inline constexpr auto $lzo1x_decompress_safe = lzo1x_decompress_safe;

	inline constexpr auto $lzo1x_1_compress = lzo1x_1_compress;

	inline constexpr auto $LZO1X_1_MEM_COMPRESS = LZO1X_1_MEM_COMPRESS;

	inline constexpr auto $lzo1x_1_11_compress = lzo1x_1_11_compress;

	inline constexpr auto $LZO1X_1_11_MEM_COMPRESS = LZO1X_1_11_MEM_COMPRESS;

	inline constexpr auto $lzo1x_1_12_compress = lzo1x_1_12_compress;

	inline constexpr auto $LZO1X_1_12_MEM_COMPRESS = LZO1X_1_12_MEM_COMPRESS;

	inline constexpr auto $lzo1x_1_15_compress = lzo1x_1_15_compress;

	inline constexpr auto $LZO1X_1_15_MEM_COMPRESS = LZO1X_1_15_MEM_COMPRESS;

	inline constexpr auto $lzo1x_999_compress_level = lzo1x_999_compress_level;

	inline constexpr auto $LZO1X_999_MEM_COMPRESS = LZO1X_999_MEM_COMPRESS;

	inline constexpr auto $lzo1y_decompress_safe = lzo1y_decompress_safe;

	inline constexpr auto $lzo1y_1_compress = lzo1y_1_compress;

	inline constexpr auto $LZO1Y_MEM_COMPRESS = LZO1Y_MEM_COMPRESS;

	inline constexpr auto $lzo1y_999_compress_level = lzo1y_999_compress_level;

	inline constexpr auto $LZO1Y_999_MEM_COMPRESS = LZO1Y_999_MEM_COMPRESS;

	inline constexpr auto $lzo1z_decompress_safe = lzo1z_decompress_safe;

	inline constexpr auto $lzo1z_999_compress_level = lzo1z_999_compress_level;

	inline constexpr auto $LZO1Z_999_MEM_COMPRESS = LZO1Z_999_MEM_COMPRESS;

	inline constexpr auto $lzo2a_decompress_safe = lzo2a_decompress_safe;

	inline constexpr auto $lzo2a_999_compress = lzo2a_999_compress;

	inline constexpr auto $LZO2A_999_MEM_COMPRESS = LZO2A_999_MEM_COMPRESS;

	inline constexpr auto $LZO_E_OK = LZO_E_OK;

	inline auto $lzo_init(
	) -> int {
		return lzo_init();
	}

	#pragma clang diagnostic pop

}
