module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.data.compression.lizard.uncompress;
import twinning.kernel.utility;
import twinning.kernel.tool.data.compression.lizard.common;
import twinning.kernel.dependency.lizard;

export namespace Twinning::Kernel::Tool::Data::Compression::Lizard {

	struct Uncompress :
		Common {

		using Common = Common;

		// ----------------

		inline static auto process_whole(
			OutputBinaryStreamView & raw,
			InputBinaryStreamView &  ripe,
			Container const &        container
		) -> Void {
			auto z_ripe_size = unmake_box<int>(ripe.rest());
			auto z_raw_size = unmake_box<int>(raw.rest());
			z_raw_size = Dependency::lizard::$Lizard_decompress_safe(
				unmake_pointer_unsafe<char>(ripe.current()),
				unmake_pointer_unsafe<char>(raw.current()),
				z_ripe_size,
				z_raw_size
			);
			assert_test(z_raw_size >= 0);
			ripe.forward(ripe.rest());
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
