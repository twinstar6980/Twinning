module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.data.compression.lzo.uncompress;
import twinning.kernel.utility;
import twinning.kernel.tool.data.compression.lzo.common;
import twinning.kernel.dependency.lzo;

export namespace Twinning::Kernel::Tool::Data::Compression::Lzo {

	struct Uncompress :
		Common {

		using Common = Common;

		// ----------------

		inline static auto process_whole(
			OutputBinaryStreamView & raw,
			InputBinaryStreamView &  ripe,
			Container const &        container,
			Series const &           series
		) -> Void {
			auto z_state = int{};
			auto z_uncompressor = std::function<int (Dependency::lzo::$lzo_bytep_const, Dependency::lzo::$lzo_uint, Dependency::lzo::$lzo_bytep, Dependency::lzo::$lzo_uintp, Dependency::lzo::$lzo_voidp)>{};
			do {
				if (series == Series::Constant::v1()) {
					z_uncompressor = Dependency::lzo::$lzo1_decompress;
					break;
				}
				if (series == Series::Constant::v1a()) {
					z_uncompressor = Dependency::lzo::$lzo1a_decompress;
					break;
				}
				if (series == Series::Constant::v1b()) {
					z_uncompressor = Dependency::lzo::$lzo1b_decompress_safe;
					break;
				}
				if (series == Series::Constant::v1c()) {
					z_uncompressor = Dependency::lzo::$lzo1c_decompress_safe;
					break;
				}
				if (series == Series::Constant::v1f()) {
					z_uncompressor = Dependency::lzo::$lzo1f_decompress_safe;
					break;
				}
				if (series == Series::Constant::v1x()) {
					z_uncompressor = Dependency::lzo::$lzo1x_decompress_safe;
					break;
				}
				if (series == Series::Constant::v1y()) {
					z_uncompressor = Dependency::lzo::$lzo1y_decompress_safe;
					break;
				}
				if (series == Series::Constant::v1z()) {
					z_uncompressor = Dependency::lzo::$lzo1z_decompress_safe;
					break;
				}
				if (series == Series::Constant::v2a()) {
					z_uncompressor = Dependency::lzo::$lzo2a_decompress_safe;
					break;
				}
				throw UnreachableException{};
			}
			while (false);
			z_state = Dependency::lzo::$lzo_init();
			assert_test(z_state == Dependency::lzo::$LZO_E_OK);
			auto z_ripe_size = unmake_box<Dependency::lzo::$lzo_uint>(ripe.rest());
			auto z_raw_size = unmake_box<Dependency::lzo::$lzo_uint>(raw.rest());
			z_state = z_uncompressor(
				unmake_pointer_unsafe<Dependency::lzo::$lzo_byte>(ripe.current()),
				z_ripe_size,
				unmake_pointer_unsafe<Dependency::lzo::$lzo_byte>(raw.current()),
				&z_raw_size,
				nullptr
			);
			assert_test(z_state == Dependency::lzo::$LZO_E_OK);
			ripe.forward(make_box<Size>(z_ripe_size));
			raw.forward(make_box<Size>(z_raw_size));
			return;
		}

		// ----------------

		inline static auto process(
			OutputBinaryStreamView & raw_,
			InputBinaryStreamView &  ripe_,
			Container const &        container,
			Series const &           series
		) -> Void {
			M_use_split_stream_of(raw);
			M_use_split_stream_of(ripe);
			return process_whole(raw, ripe, container, series);
		}

	};

}
