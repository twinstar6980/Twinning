module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.data.compression.lizard.compress;
import twinning.kernel.utility;
import twinning.kernel.tool.data.compression.lizard.common;
import twinning.kernel.dependency.lizard;

export namespace Twinning::Kernel::Tool::Data::Compression::Lizard {

	struct Compress :
		Common {

		using Common = Common;

		// ----------------

		inline static auto process_whole(
			InputBinaryStreamView &  raw,
			OutputBinaryStreamView & ripe,
			Container const &        container,
			Integer const &          level
		) -> Void {
			assert_test(make_box<Integer>(Dependency::lizard::$LIZARD_MIN_CLEVEL) <= level && level <= make_box<Integer>(Dependency::lizard::$LIZARD_MAX_CLEVEL));
			auto z_raw_size = unmake_box<int>(raw.rest());
			auto z_ripe_size = unmake_box<int>(ripe.rest());
			z_ripe_size = Dependency::lizard::$Lizard_compress(
				unmake_pointer_unsafe<char>(raw.current()),
				unmake_pointer_unsafe<char>(ripe.current()),
				z_raw_size,
				z_ripe_size,
				unmake_box<int>(level)
			);
			assert_test(z_ripe_size != 0);
			raw.forward(make_box<Size>(z_raw_size));
			ripe.forward(make_box<Size>(z_ripe_size));
			return;
		}

		// ----------------

		inline static auto estimate_whole(
			Size const &      raw_size,
			Size &            ripe_size_bound,
			Container const & container
		) -> Void {
			auto z_raw_size = unmake_box<int>(raw_size);
			auto z_ripe_size = Dependency::lizard::$Lizard_compressBound(
				z_raw_size
			);
			assert_test(z_ripe_size != 0);
			assert_test(z_ripe_size >= z_raw_size);
			ripe_size_bound = make_box<Size>(z_ripe_size);
			return;
		}

		// ----------------

		inline static auto process(
			InputBinaryStreamView &  raw_,
			OutputBinaryStreamView & ripe_,
			Container const &        container,
			Integer const &          level
		) -> Void {
			M_use_split_stream_of(raw);
			M_use_split_stream_of(ripe);
			return process_whole(raw, ripe, container, level);
		}

		inline static auto estimate(
			Size const &      raw_size,
			Size &            ripe_size_bound,
			Container const & container
		) -> Void {
			restruct_instance(ripe_size_bound);
			return estimate_whole(raw_size, ripe_size_bound, container);
		}

	};

}
