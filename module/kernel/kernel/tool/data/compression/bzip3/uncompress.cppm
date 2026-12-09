module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.data.compression.bzip3.uncompress;
import twinning.kernel.utility;
import twinning.kernel.tool.data.compression.bzip3.common;
import twinning.kernel.dependency.bzip3;

export namespace Twinning::Kernel::Tool::Data::Compression::Bzip3 {

	struct Uncompress :
		Common {

		using Common = Common;

		// ----------------

		inline static auto process_whole(
			OutputBinaryStreamView & raw,
			InputBinaryStreamView &  ripe,
			Container const &        container
		) -> Void {
			auto z_raw_size = unmake_box<std::size_t>(raw.rest());
			auto z_ripe_size = unmake_box<std::size_t>(ripe.rest());
			auto z_state = Dependency::bzip3::$bz3_decompress(
				unmake_pointer_unsafe<std::uint8_t>(ripe.current()),
				unmake_pointer_unsafe<std::uint8_t>(raw.current()),
				z_ripe_size,
				&z_raw_size
			);
			assert_test(z_state == Dependency::bzip3::$BZ3_OK);
			ripe.forward(make_box<Size>(z_ripe_size));
			raw.forward(make_box<Size>(z_raw_size));
			return;
		}

		// ----------------

		inline static auto process(
			OutputBinaryStreamView & raw_,
			InputBinaryStreamView &  ripe_,
			Container const &        container
		) -> Void {
			M_use_split_stream_of(raw);
			M_use_split_stream_of(ripe);
			return process_whole(raw, ripe, container);
		}

	};

}
