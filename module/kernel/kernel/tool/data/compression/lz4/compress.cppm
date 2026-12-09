module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.data.compression.lz4.compress;
import twinning.kernel.utility;
import twinning.kernel.tool.data.compression.lz4.common;
import twinning.kernel.dependency.lz4;

export namespace Twinning::Kernel::Tool::Data::Compression::Lz4 {

	struct Compress :
		Common {

		using Common = Common;

		// ----------------

		inline static auto process_whole(
			InputBinaryStreamView &  raw,
			OutputBinaryStreamView & ripe,
			Container const &        container,
			Boolean const &          use_high,
			Integer const &          acceleration,
			Integer const &          level
		) -> Void {
			assert_test(1_i <= acceleration && acceleration <= make_box<Integer>(Dependency::lz4::$LZ4_ACCELERATION_MAX));
			assert_test(make_box<Integer>(Dependency::lz4::$LZ4HC_CLEVEL_MIN) <= level && level <= make_box<Integer>(Dependency::lz4::$LZ4HC_CLEVEL_MAX));
			if (container.value == Container::Constant::none().value) {
				assert_test(raw.rest() <= make_box<Size>(Dependency::lz4::$LZ4_MAX_INPUT_SIZE));
				auto z_raw_size = unmake_box<int>(raw.rest());
				auto z_ripe_size = unmake_box<int>(ripe.rest());
				auto z_compressor = !use_high ? Dependency::lz4::$LZ4_compress_fast : Dependency::lz4::$LZ4_compress_HC;
				z_ripe_size = z_compressor(
					unmake_pointer_unsafe<char>(raw.current()),
					unmake_pointer_unsafe<char>(ripe.current()),
					z_raw_size,
					z_ripe_size,
					unmake_box<int>(!use_high ? acceleration : level)
				);
				assert_test(z_ripe_size > 0);
				raw.forward(make_box<Size>(z_raw_size));
				ripe.forward(make_box<Size>(z_ripe_size));
			}
			else if (container.value == Container::Constant::frame().value) {
				auto z_preference = Dependency::lz4::$LZ4F_preferences_t{
					.frameInfo = {},
					.compressionLevel = unmake_box<int>(!use_high ? -(acceleration - 1_i) : level),
					.autoFlush = 0,
					.favorDecSpeed = 0,
					.nbWorkers = 0,
					.reserved1 = 0,
					.reserved0 = 0,
				};
				auto z_raw_size = unmake_box<std::size_t>(raw.rest());
				auto z_ripe_size = unmake_box<std::size_t>(ripe.rest());
				z_ripe_size = Dependency::lz4::$LZ4F_compressFrame(
					unmake_pointer_unsafe<char>(ripe.current()),
					z_ripe_size,
					unmake_pointer_unsafe<char>(raw.current()),
					z_raw_size,
					&z_preference
				);
				assert_test(!Dependency::lz4::$LZ4F_isError(z_ripe_size));
				raw.forward(make_box<Size>(z_raw_size));
				ripe.forward(make_box<Size>(z_ripe_size));
			}
			else {
				throw UnreachableException{};
			}
			return;
		}

		// ----------------

		inline static auto estimate_whole(
			Size const &      raw_size,
			Size &            ripe_size_bound,
			Container const & container
		) -> Void {
			if (container.value == Container::Constant::none().value) {
				assert_test(raw_size <= make_box<Size>(Dependency::lz4::$LZ4_MAX_INPUT_SIZE));
				auto z_raw_size = unmake_box<int>(raw_size);
				auto z_ripe_size = Dependency::lz4::$LZ4_compressBound(
					z_raw_size
				);
				assert_test(z_ripe_size >= z_raw_size);
				ripe_size_bound = make_box<Size>(z_ripe_size);
			}
			else if (container.value == Container::Constant::frame().value) {
				auto z_raw_size = unmake_box<std::size_t>(raw_size);
				auto z_ripe_size = Dependency::lz4::$LZ4F_compressFrameBound(
					z_raw_size,
					nullptr
				);
				assert_test(z_ripe_size >= z_raw_size);
				ripe_size_bound = make_box<Size>(z_ripe_size);
			}
			else {
				throw UnreachableException{};
			}
			return;
		}

		// ----------------

		inline static auto process(
			InputBinaryStreamView &  raw_,
			OutputBinaryStreamView & ripe_,
			Container const &        container,
			Boolean const &          use_high,
			Integer const &          acceleration,
			Integer const &          level
		) -> Void {
			M_use_split_stream_of(raw);
			M_use_split_stream_of(ripe);
			return process_whole(raw, ripe, container, use_high, acceleration, level);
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
