module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.data.compression.bzip2.uncompress;
import twinning.kernel.utility;
import twinning.kernel.tool.data.compression.bzip2.common;
import twinning.kernel.dependency.bzip2;

export namespace Twinning::Kernel::Tool::Data::Compression::Bzip2 {

	struct Uncompress :
		Common {

		using Common = Common;

		// ----------------

		inline static auto process_whole(
			OutputBinaryStreamView & raw,
			InputBinaryStreamView &  ripe,
			Container const &        container,
			Boolean const &          use_small
		) -> Void {
			auto z_state = int{};
			auto z_stream = Dependency::bzip2::$bz_stream{
				.next_in = unmake_pointer_unsafe<char>(as_variable_pointer(ripe.current())),
				.avail_in = unmake_box<unsigned int>(ripe.rest()),
				.total_in_lo32 = 0,
				.total_in_hi32 = 0,
				.next_out = unmake_pointer_unsafe<char>(raw.current()),
				.avail_out = unmake_box<unsigned int>(raw.rest()),
				.total_out_lo32 = 0,
				.total_out_hi32 = 0,
				.state = nullptr,
				.bzalloc = nullptr,
				.bzfree = nullptr,
				.opaque = nullptr,
			};
			z_state = Dependency::bzip2::$BZ2_bzDecompressInit(
				&z_stream,
				0,
				unmake_box<int>(use_small)
			);
			assert_test(z_state == Dependency::bzip2::$BZ_OK);
			z_state = Dependency::bzip2::$BZ2_bzDecompress(
				&z_stream
			);
			assert_test(z_state == Dependency::bzip2::$BZ_STREAM_END);
			z_state = Dependency::bzip2::$BZ2_bzDecompressEnd(
				&z_stream
			);
			assert_test(z_state == Dependency::bzip2::$BZ_OK);
			auto z_ripe_size = static_cast<std::uint64_t>(z_stream.total_in_hi32) << 32zu | static_cast<std::uint64_t>(z_stream.total_in_lo32) << 0zu;
			auto z_raw_size = static_cast<std::uint64_t>(z_stream.total_out_hi32) << 32zu | static_cast<std::uint64_t>(z_stream.total_out_lo32) << 0zu;
			ripe.forward(make_box<Size>(z_ripe_size));
			raw.forward(make_box<Size>(z_raw_size));
			return;
		}

		// ----------------

		inline static auto process(
			OutputBinaryStreamView & raw_,
			InputBinaryStreamView &  ripe_,
			Container const &        container,
			Boolean const &          use_small
		) -> Void {
			M_use_split_stream_of(raw);
			M_use_split_stream_of(ripe);
			return process_whole(raw, ripe, container, use_small);
		}

	};

}
