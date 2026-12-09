module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.data.compression.deflate.uncompress;
import twinning.kernel.utility;
import twinning.kernel.tool.data.compression.deflate.common;
import twinning.kernel.dependency.zlib;

export namespace Twinning::Kernel::Tool::Data::Compression::Deflate {

	struct Uncompress :
		Common {

		using Common = Common;

		// ----------------

		inline static auto process_whole(
			OutputBinaryStreamView & raw,
			InputBinaryStreamView &  ripe,
			Container const &        container,
			Integer const &          window_exponent
		) -> Void {
			assert_test(8_i <= window_exponent && window_exponent <= make_box<Integer>(Dependency::zlib::$MAX_WBITS));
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
				.next_in = unmake_pointer_unsafe<Dependency::zlib::$Bytef>(ripe.current()),
				.avail_in = unmake_box<Dependency::zlib::$uInt>(ripe.rest()),
				.total_in = 0,
				.next_out = unmake_pointer_unsafe<Dependency::zlib::$Bytef>(raw.current()),
				.avail_out = unmake_box<Dependency::zlib::$uInt>(raw.rest()),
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
			z_state = Dependency::zlib::$inflateInit2_(
				&z_stream,
				z_window_exponent,
				Dependency::zlib::$ZLIB_VERSION,
				unmake_box<int>(type_byte_size_of<Dependency::zlib::$z_stream>())
			);
			assert_test(z_state == Dependency::zlib::$Z_OK);
			z_state = Dependency::zlib::$inflate(
				&z_stream,
				Dependency::zlib::$Z_NO_FLUSH
			);
			assert_test(z_state == Dependency::zlib::$Z_STREAM_END);
			z_state = Dependency::zlib::$inflateEnd(
				&z_stream
			);
			assert_test(z_state == Dependency::zlib::$Z_OK);
			auto z_ripe_size = z_stream.total_in;
			auto z_raw_size = z_stream.total_out;
			ripe.forward(make_box<Size>(z_ripe_size));
			raw.forward(make_box<Size>(z_raw_size));
			return;
		}

		// ----------------

		inline static auto process(
			OutputBinaryStreamView & raw_,
			InputBinaryStreamView &  ripe_,
			Container const &        container,
			Integer const &          window_exponent
		) -> Void {
			M_use_split_stream_of(raw);
			M_use_split_stream_of(ripe);
			return process_whole(raw, ripe, container, window_exponent);
		}

	};

}
