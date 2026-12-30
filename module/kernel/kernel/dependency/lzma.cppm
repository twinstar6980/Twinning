module;

// ReSharper disable IdentifierTypo CppInconsistentNaming

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Weverything"

#include "dependency/lzma/origin/C/LzmaLib.h"
#include "dependency/lzma/origin/CPP/7zip/Compress/StdAfx.h"
#include "dependency/lzma/origin/CPP/7zip/Compress/LzxDecoder.h"

#pragma clang diagnostic pop

export module twinning.kernel.dependency.lzma;

export namespace Twinning::Kernel::Dependency::lzma {

	using $Byte = Byte;

	inline constexpr auto $SZ_OK = SZ_OK;

	inline constexpr auto $LZMA_PROPS_SIZE = LZMA_PROPS_SIZE;

	inline constexpr auto $LzmaCompress = LzmaCompress;

	inline constexpr auto $LzmaUncompress = LzmaUncompress;

	using $LzxDecoder = NCompress::NLzx::CDecoder;

}
