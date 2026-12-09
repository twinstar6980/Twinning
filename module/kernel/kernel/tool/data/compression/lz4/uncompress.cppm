module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.data.compression.lz4.uncompress;
import twinning.kernel.utility;
import twinning.kernel.tool.data.compression.lz4.common;
import twinning.kernel.dependency.lz4;

export namespace Twinning::Kernel::Tool::Data::Compression::Lz4 {

	struct Uncompress :
		Common {

		using Common = Common;

		// ----------------

		inline static auto process_whole(
			OutputBinaryStreamView & raw,
			InputBinaryStreamView &  ripe,
			Container const &        container
		) -> Void {
			if (container.value == Container::Constant::none().value) {
				assert_test(ripe.rest() <= make_box<Size>(Dependency::lz4::$LZ4_MAX_INPUT_SIZE));
				auto z_ripe_size = unmake_box<int>(ripe.rest());
				auto z_raw_size = unmake_box<int>(raw.rest());
				z_raw_size = Dependency::lz4::$LZ4_decompress_safe(
					unmake_pointer_unsafe<char>(ripe.current()),
					unmake_pointer_unsafe<char>(raw.current()),
					z_ripe_size,
					z_raw_size
				);
				assert_test(z_raw_size >= 0);
				ripe.forward(make_box<Size>(z_ripe_size));
				raw.forward(make_box<Size>(z_raw_size));
			}
			else if (container.value == Container::Constant::frame().value) {
				auto z_state = std::size_t{};
				auto z_context = ZPointer<Dependency::lz4::$LZ4F_dctx>{};
				z_state = Dependency::lz4::$LZ4F_createDecompressionContext(&z_context, Dependency::lz4::$LZ4F_VERSION);
				assert_test(!Dependency::lz4::$LZ4F_isError(z_state));
				auto _ = make_finalizer(
					[&] {
						Dependency::lz4::$LZ4F_freeDecompressionContext(z_context);
					}
				);
				auto z_ripe_size = unmake_box<std::size_t>(ripe.rest());
				auto z_raw_size = unmake_box<std::size_t>(raw.rest());
				z_state = Dependency::lz4::$LZ4F_decompress(
					z_context,
					unmake_pointer_unsafe<char>(raw.current()),
					&z_raw_size,
					unmake_pointer_unsafe<char>(ripe.current()),
					&z_ripe_size,
					nullptr
				);
				assert_test(!Dependency::lz4::$LZ4F_isError(z_state));
				assert_test(z_ripe_size == 0);
				ripe.forward(make_box<Size>(z_ripe_size));
				raw.forward(make_box<Size>(z_raw_size));
			}
			else {
				throw UnreachableException{};
			}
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
