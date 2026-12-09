module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.data.compression.bzip3.compress;
import twinning.kernel.utility;
import twinning.kernel.tool.data.compression.bzip3.common;
import twinning.kernel.dependency.bzip3;

export namespace Twinning::Kernel::Tool::Data::Compression::Bzip3 {

	struct Compress :
		Common {

		using Common = Common;

		// ----------------

		inline static auto process_whole(
			InputBinaryStreamView &  raw,
			OutputBinaryStreamView & ripe,
			Container const &        container,
			Integer const &          block_size
		) -> Void {
			assert_test(65_i * 1024_i <= block_size);
			auto z_raw_size = unmake_box<std::size_t>(raw.rest());
			auto z_ripe_size = unmake_box<std::size_t>(ripe.rest());
			auto z_state = Dependency::bzip3::$bz3_compress(
				unmake_box<std::uint32_t>(block_size),
				unmake_pointer_unsafe<std::uint8_t>(raw.current()),
				unmake_pointer_unsafe<std::uint8_t>(ripe.current()),
				z_raw_size,
				&z_ripe_size
			);
			assert_test(z_state == Dependency::bzip3::$BZ3_OK);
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
			auto z_raw_size = unmake_box<std::size_t>(raw_size);
			auto z_ripe_size = Dependency::bzip3::$bz3_bound(
				z_raw_size
			);
			assert_test(z_ripe_size >= z_raw_size);
			ripe_size_bound = make_box<Size>(z_ripe_size);
			return;
		}

		// ----------------

		inline static auto process(
			InputBinaryStreamView &  raw_,
			OutputBinaryStreamView & ripe_,
			Container const &        container,
			Integer const &          block_size
		) -> Void {
			M_use_split_stream_of(raw);
			M_use_split_stream_of(ripe);
			return process_whole(raw, ripe, container, block_size);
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
