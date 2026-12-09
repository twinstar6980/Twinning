module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.data.compression.lzma1.compress;
import twinning.kernel.utility;
import twinning.kernel.tool.data.compression.lzma1.common;
import twinning.kernel.dependency.lzma;

export namespace Twinning::Kernel::Tool::Data::Compression::Lzma1 {

	struct Compress :
		Common {

		using Common = Common;

		// ----------------

		inline static auto process_whole(
			InputBinaryStreamView &  raw,
			OutputBinaryStreamView & ripe,
			Container const &        container,
			Integer const &          level,
			Integer const &          dictionary_size,
			Integer const &          literal_context,
			Integer const &          literal_position,
			Integer const &          position_bit,
			Integer const &          fast_byte
		) -> Void {
			assert_test(0_i <= level && level <= 9_i);
			assert_test(dictionary_size == -1_i || 4_i * 1024_i < dictionary_size && dictionary_size <= 128_i * 1024_i * 1024_i);
			assert_test(literal_context == -1_i || 0_i <= literal_context && literal_context <= 8_i);
			assert_test(literal_position == -1_i || 0_i <= literal_position && literal_position <= 4_i);
			assert_test(position_bit == -1_i || 0_i <= position_bit && position_bit <= 4_i);
			assert_test(fast_byte == -1_i || 5_i <= fast_byte && fast_byte <= 273_i);
			auto property = ripe.split_forward(make_box<Size>(Dependency::lzma::$LZMA_PROPS_SIZE)).view();
			ripe.write(cast_box<IntegerU64>(raw.rest()));
			auto z_raw_size = unmake_box<std::size_t>(raw.rest());
			auto z_ripe_size = unmake_box<std::size_t>(ripe.rest());
			auto z_property_size = unmake_box<std::size_t>(property.size());
			auto z_state = int{};
			z_state = Dependency::lzma::$LzmaCompress(
				unmake_pointer_unsafe<Dependency::lzma::$Byte>(ripe.current()),
				&z_ripe_size,
				unmake_pointer_unsafe<Dependency::lzma::$Byte>(raw.current()),
				z_raw_size,
				unmake_pointer_unsafe<Dependency::lzma::$Byte>(property.data()),
				&z_property_size,
				unmake_box<int>(level),
				unmake_box<unsigned>(dictionary_size == -1_i ? 0_i : dictionary_size),
				unmake_box<int>(literal_context == -1_i ? -1_i : literal_context),
				unmake_box<int>(literal_position == -1_i ? -1_i : literal_position),
				unmake_box<int>(position_bit == -1_i ? -1_i : position_bit),
				unmake_box<int>(fast_byte == -1_i ? -1_i : fast_byte),
				-1
			);
			assert_test(z_state == Dependency::lzma::$SZ_OK);
			assert_test(z_property_size == unmake_box<std::size_t>(property.size()));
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
			ripe_size_bound = 5_sz + cast_box<Size>(Math::ceil(cast_box<Floater>(raw_size) * 1.1_f)) + 1024_sz * 16_sz;
			return;
		}

		// ----------------

		inline static auto process(
			InputBinaryStreamView &  raw_,
			OutputBinaryStreamView & ripe_,
			Container const &        container,
			Integer const &          level,
			Integer const &          dictionary_size,
			Integer const &          literal_context,
			Integer const &          literal_position,
			Integer const &          position_bit,
			Integer const &          fast_byte
		) -> Void {
			M_use_split_stream_of(raw);
			M_use_split_stream_of(ripe);
			return process_whole(raw, ripe, container, level, dictionary_size, literal_context, literal_position, position_bit, fast_byte);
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
