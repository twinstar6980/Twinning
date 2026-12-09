module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.data.compression.deflate.compress;
import twinning.kernel.utility;
import twinning.kernel.tool.data.compression.deflate.common;
import twinning.kernel.dependency.zlib;

export namespace Twinning::Kernel::Tool::Data::Compression::Deflate {

	struct Compress :
		Common {

		using Common = Common;

		// ----------------

		inline static auto process_whole(
			InputBinaryStreamView &  raw,
			OutputBinaryStreamView & ripe,
			Container const &        container,
			Integer const &          level,
			Integer const &          window_exponent,
			Integer const &          memory_level,
			StrategyMode const &     strategy_mode
		) -> Void {
			assert_test(make_box<Integer>(Dependency::zlib::$Z_NO_COMPRESSION) <= level && level <= make_box<Integer>(Dependency::zlib::$Z_BEST_COMPRESSION));
			assert_test(8_i <= window_exponent && window_exponent <= make_box<Integer>(Dependency::zlib::$MAX_WBITS));
			assert_test(1_i <= memory_level && memory_level <= make_box<Integer>(Dependency::zlib::$MAX_MEM_LEVEL));
			assert_test(!(window_exponent == 8_i && container != Container::Constant::zlib()));
			auto z_state = int{};
			auto z_window_exponent = unmake_box<int>(window_exponent);
			switch (container.value) {
				case Container::Constant::none().value: {
					z_window_exponent = -z_window_exponent;
					break;
				}
				case Container::Constant::zlib().value: {
					z_window_exponent = +z_window_exponent;
					break;
				}
				case Container::Constant::gzip().value: {
					z_window_exponent = +z_window_exponent + 16;
					break;
				}
				default: throw UnreachableException{};
			}
			auto z_stream = Dependency::zlib::$z_stream{
				.next_in = unmake_pointer_unsafe<Dependency::zlib::$Bytef>(raw.current()),
				.avail_in = unmake_box<Dependency::zlib::$uInt>(raw.rest()),
				.total_in = 0,
				.next_out = unmake_pointer_unsafe<Dependency::zlib::$Bytef>(ripe.current()),
				.avail_out = unmake_box<Dependency::zlib::$uInt>(ripe.rest()),
				.total_out = 0,
				.msg = nullptr,
				.state = nullptr,
				.zalloc = nullptr,
				.zfree = nullptr,
				.opaque = nullptr,
				.data_type = 0,
				.adler = 0,
				.reserved = 0,
			};
			z_state = Dependency::zlib::$deflateInit2_(
				&z_stream,
				unmake_box<int>(level),
				Dependency::zlib::$Z_DEFLATED,
				z_window_exponent,
				unmake_box<int>(memory_level),
				unmake_box<int>(strategy_mode),
				Dependency::zlib::$ZLIB_VERSION,
				unmake_box<int>(type_byte_size_of<Dependency::zlib::$z_stream>())
			);
			assert_test(z_state == Dependency::zlib::$Z_OK);
			z_state = Dependency::zlib::$deflate(
				&z_stream,
				Dependency::zlib::$Z_NO_FLUSH
			);
			assert_test(z_state == Dependency::zlib::$Z_OK);
			z_state = Dependency::zlib::$deflate(
				&z_stream,
				Dependency::zlib::$Z_FINISH
			);
			assert_test(z_state == Dependency::zlib::$Z_STREAM_END);
			z_state = Dependency::zlib::$deflateEnd(
				&z_stream
			);
			assert_test(z_state == Dependency::zlib::$Z_OK);
			assert_test(z_stream.avail_in == 0);
			auto z_raw_size = z_stream.total_in;
			auto z_ripe_size = z_stream.total_out;
			assert_test(make_box<Size>(z_raw_size) == raw.rest());
			raw.forward(make_box<Size>(z_raw_size));
			ripe.forward(make_box<Size>(z_ripe_size));
			return;
		}

		// ----------------

		inline static auto estimate_whole(
			Size const &         raw_size,
			Size &               ripe_size_bound,
			Container const &    container,
			Integer const &      level,
			Integer const &      window_exponent,
			Integer const &      memory_level,
			StrategyMode const & strategy_mode
		) -> Void {
			assert_test(make_box<Integer>(Dependency::zlib::$Z_NO_COMPRESSION) <= level && level <= make_box<Integer>(Dependency::zlib::$Z_BEST_COMPRESSION));
			assert_test(8_i <= window_exponent && window_exponent <= make_box<Integer>(Dependency::zlib::$MAX_WBITS));
			assert_test(1_i <= memory_level && memory_level <= make_box<Integer>(Dependency::zlib::$MAX_MEM_LEVEL));
			assert_test(!(window_exponent == 8_i && container != Container::Constant::zlib()));
			auto z_state = int{};
			auto z_window_exponent = unmake_box<int>(window_exponent);
			switch (container.value) {
				case Container::Constant::none().value: {
					z_window_exponent = -z_window_exponent;
					break;
				}
				case Container::Constant::zlib().value: {
					z_window_exponent = +z_window_exponent;
					break;
				}
				case Container::Constant::gzip().value: {
					z_window_exponent = +z_window_exponent + 16;
					break;
				}
				default: throw UnreachableException{};
			}
			auto z_stream = Dependency::zlib::$z_stream{
				.next_in = nullptr,
				.avail_in = 0,
				.total_in = 0,
				.next_out = nullptr,
				.avail_out = 0,
				.total_out = 0,
				.msg = nullptr,
				.state = nullptr,
				.zalloc = nullptr,
				.zfree = nullptr,
				.opaque = nullptr,
				.data_type = 0,
				.adler = 0,
				.reserved = 0,
			};
			z_state = Dependency::zlib::$deflateInit2_(
				&z_stream,
				unmake_box<int>(level),
				Dependency::zlib::$Z_DEFLATED,
				z_window_exponent,
				unmake_box<int>(memory_level),
				unmake_box<int>(strategy_mode),
				Dependency::zlib::$ZLIB_VERSION,
				unmake_box<int>(type_byte_size_of<Dependency::zlib::$z_stream>())
			);
			assert_test(z_state == Dependency::zlib::$Z_OK);
			auto z_raw_size = unmake_box<Dependency::zlib::$z_size_t>(raw_size);
			auto z_ripe_size = Dependency::zlib::$deflateBound_z(
				&z_stream,
				z_raw_size
			);
			assert_test(z_ripe_size != static_cast<Dependency::zlib::$z_size_t>(-1));
			assert_test(z_ripe_size >= z_raw_size);
			ripe_size_bound = make_box<Size>(z_ripe_size);
			z_state = Dependency::zlib::$deflateEnd(
				&z_stream
			);
			assert_test(z_state == Dependency::zlib::$Z_OK);
			return;
		}

		// ----------------

		inline static auto process(
			InputBinaryStreamView &  raw_,
			OutputBinaryStreamView & ripe_,
			Container const &        container,
			Integer const &          level,
			Integer const &          window_exponent,
			Integer const &          memory_level,
			StrategyMode const &     strategy_mode
		) -> Void {
			M_use_split_stream_of(raw);
			M_use_split_stream_of(ripe);
			return process_whole(raw, ripe, container, level, window_exponent, memory_level, strategy_mode);
		}

		inline static auto estimate(
			Size const &         raw_size,
			Size &               ripe_size_bound,
			Container const &    container,
			Integer const &      level,
			Integer const &      window_exponent,
			Integer const &      memory_level,
			StrategyMode const & strategy_mode
		) -> Void {
			restruct_instance(ripe_size_bound);
			return estimate_whole(raw_size, ripe_size_bound, container, level, window_exponent, memory_level, strategy_mode);
		}

	};

}
