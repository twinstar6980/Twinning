module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.data.compression.lzo.compress;
import twinning.kernel.utility;
import twinning.kernel.tool.data.compression.lzo.common;
import twinning.kernel.dependency.lzo;

export namespace Twinning::Kernel::Tool::Data::Compression::Lzo {

	struct Compress :
		Common {

		using Common = Common;

		// ----------------

		inline static auto process_whole(
			InputBinaryStreamView &  raw,
			OutputBinaryStreamView & ripe,
			Container const &        container,
			Series const &           series,
			Algorithm const &        algorithm,
			Integer const &          level
		) -> Void {
			auto z_state = int{};
			auto z_compressor = std::function<int (Dependency::lzo::$lzo_bytep_const, Dependency::lzo::$lzo_uint, Dependency::lzo::$lzo_bytep, Dependency::lzo::$lzo_uintp, Dependency::lzo::$lzo_voidp)>{};
			auto z_work_size = Dependency::lzo::$lzo_uint32_t{};
			do {
				if (series == Series::Constant::v1() && algorithm == Algorithm::Constant::v1() && level == 1_i) {
					z_compressor = Dependency::lzo::$lzo1_compress;
					z_work_size = Dependency::lzo::$LZO1_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1() && algorithm == Algorithm::Constant::v1() && level == 99_i) {
					z_compressor = Dependency::lzo::$lzo1_99_compress;
					z_work_size = Dependency::lzo::$LZO1_99_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1a() && algorithm == Algorithm::Constant::v1() && level == 1_i) {
					z_compressor = Dependency::lzo::$lzo1a_compress;
					z_work_size = Dependency::lzo::$LZO1A_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1a() && algorithm == Algorithm::Constant::v1() && level == 99_i) {
					z_compressor = Dependency::lzo::$lzo1a_99_compress;
					z_work_size = Dependency::lzo::$LZO1A_99_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1b() && algorithm == Algorithm::Constant::v1() && 1_i <= level && level <= 9_i) {
					z_compressor = [level](auto in, auto in_len, auto out, auto out_len, auto wrk) {
						return Dependency::lzo::$lzo1b_compress(in, in_len, out, out_len, wrk, unmake_box<int>(level));
					};
					z_work_size = Dependency::lzo::$LZO1B_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1b() && algorithm == Algorithm::Constant::v1() && level == 99_i) {
					z_compressor = Dependency::lzo::$lzo1b_99_compress;
					z_work_size = Dependency::lzo::$LZO1B_99_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1b() && algorithm == Algorithm::Constant::v999() && level == 999_i) {
					z_compressor = Dependency::lzo::$lzo1b_999_compress;
					z_work_size = Dependency::lzo::$LZO1B_999_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1c() && algorithm == Algorithm::Constant::v1() && 1_i <= level && level <= 9_i) {
					z_compressor = [level](auto in, auto in_len, auto out, auto out_len, auto wrk) {
						return Dependency::lzo::$lzo1c_compress(in, in_len, out, out_len, wrk, unmake_box<int>(level));
					};
					z_work_size = Dependency::lzo::$LZO1C_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1c() && algorithm == Algorithm::Constant::v1() && level == 99_i) {
					z_compressor = Dependency::lzo::$lzo1c_99_compress;
					z_work_size = Dependency::lzo::$LZO1C_99_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1c() && algorithm == Algorithm::Constant::v999() && level == 999_i) {
					z_compressor = Dependency::lzo::$lzo1c_999_compress;
					z_work_size = Dependency::lzo::$LZO1C_999_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1f() && algorithm == Algorithm::Constant::v1() && level == 1_i) {
					z_compressor = Dependency::lzo::$lzo1f_1_compress;
					z_work_size = Dependency::lzo::$LZO1F_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1f() && algorithm == Algorithm::Constant::v999() && level == 999_i) {
					z_compressor = Dependency::lzo::$lzo1f_999_compress;
					z_work_size = Dependency::lzo::$LZO1F_999_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1x() && algorithm == Algorithm::Constant::v1() && level == 11_i) {
					z_compressor = Dependency::lzo::$lzo1x_1_11_compress;
					z_work_size = Dependency::lzo::$LZO1X_1_11_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1x() && algorithm == Algorithm::Constant::v1() && level == 12_i) {
					z_compressor = Dependency::lzo::$lzo1x_1_12_compress;
					z_work_size = Dependency::lzo::$LZO1X_1_12_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1x() && algorithm == Algorithm::Constant::v1() && level == 14_i) {
					z_compressor = Dependency::lzo::$lzo1x_1_compress;
					z_work_size = Dependency::lzo::$LZO1X_1_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1x() && algorithm == Algorithm::Constant::v1() && level == 15_i) {
					z_compressor = Dependency::lzo::$lzo1x_1_15_compress;
					z_work_size = Dependency::lzo::$LZO1X_1_15_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1x() && algorithm == Algorithm::Constant::v999() && 1_i <= level && level <= 9_i) {
					z_compressor = [level](auto in, auto in_len, auto out, auto out_len, auto wrk) {
						return Dependency::lzo::$lzo1x_999_compress_level(in, in_len, out, out_len, wrk, nullptr, 0, nullptr, unmake_box<int>(level));
					};
					z_work_size = Dependency::lzo::$LZO1X_999_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1y() && algorithm == Algorithm::Constant::v1() && level == 14_i) {
					z_compressor = Dependency::lzo::$lzo1y_1_compress;
					z_work_size = Dependency::lzo::$LZO1Y_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1y() && algorithm == Algorithm::Constant::v999() && 1_i <= level && level <= 9_i) {
					z_compressor = [level](auto in, auto in_len, auto out, auto out_len, auto wrk) {
						return Dependency::lzo::$lzo1y_999_compress_level(in, in_len, out, out_len, wrk, nullptr, 0, nullptr, unmake_box<int>(level));
					};
					z_work_size = Dependency::lzo::$LZO1Y_999_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v1z() && algorithm == Algorithm::Constant::v999() && 1_i <= level && level <= 9_i) {
					z_compressor = [level](auto in, auto in_len, auto out, auto out_len, auto wrk) {
						return Dependency::lzo::$lzo1z_999_compress_level(in, in_len, out, out_len, wrk, nullptr, 0, nullptr, unmake_box<int>(level));
					};
					z_work_size = Dependency::lzo::$LZO1Z_999_MEM_COMPRESS;
					break;
				}
				if (series == Series::Constant::v2a() && algorithm == Algorithm::Constant::v999() && level == 999_i) {
					z_compressor = Dependency::lzo::$lzo2a_999_compress;
					z_work_size = Dependency::lzo::$LZO2A_999_MEM_COMPRESS;
					break;
				}
				throw UnsupportedException{};
			}
			while (false);
			z_state = Dependency::lzo::$lzo_init();
			assert_test(z_state == Dependency::lzo::$LZO_E_OK);
			auto work = Binary{make_box<Size>(z_work_size)};
			auto z_raw_size = unmake_box<Dependency::lzo::$lzo_uint>(raw.rest());
			auto z_ripe_size = unmake_box<Dependency::lzo::$lzo_uint>(ripe.rest());
			z_state = z_compressor(
				unmake_pointer_unsafe<Dependency::lzo::$lzo_byte>(raw.current()),
				z_raw_size,
				unmake_pointer_unsafe<Dependency::lzo::$lzo_byte>(ripe.current()),
				&z_ripe_size,
				unmake_pointer_unsafe<Dependency::lzo::$lzo_byte>(work.data())
			);
			assert_test(z_state == Dependency::lzo::$LZO_E_OK);
			raw.forward(make_box<Size>(z_raw_size));
			ripe.forward(make_box<Size>(z_ripe_size));
			return;
		}

		// ----------------

		inline static auto estimate_whole(
			Size const &      raw_size,
			Size &            ripe_size_bound,
			Container const & container,
			Series const &    series,
			Algorithm const & algorithm,
			Integer const &   level
		) -> Void {
			ripe_size_bound = raw_size + raw_size / 16_sz + 64_sz + 3_sz;
			return;
		}

		// ----------------

		inline static auto process(
			InputBinaryStreamView &  raw_,
			OutputBinaryStreamView & ripe_,
			Container const &        container,
			Series const &           series,
			Algorithm const &        algorithm,
			Integer const &          level
		) -> Void {
			M_use_split_stream_of(raw);
			M_use_split_stream_of(ripe);
			return process_whole(raw, ripe, container, series, algorithm, level);
		}

		inline static auto estimate(
			Size const &      raw_size,
			Size &            ripe_size_bound,
			Container const & container,
			Series const &    series,
			Algorithm const & algorithm,
			Integer const &   level
		) -> Void {
			restruct_instance(ripe_size_bound);
			return estimate_whole(raw_size, ripe_size_bound, container, series, algorithm, level);
		}

	};

}
