module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.popcap.trail.decode;
import twinning.kernel.utility;
import twinning.kernel.tool.popcap.trail.version;
import twinning.kernel.tool.popcap.trail.common;
import twinning.kernel.tool.common.binary_stream;

export namespace Twinning::Kernel::Tool::Popcap::Trail {

	template <auto t_version> requires (check_version(t_version, {}, {}))
	struct Decode :
		Common<t_version>,
		CommonBinaryStreamExchangeForInput {

		using Common = Common<t_version>;

		using typename Common::Definition;

		using typename Common::MagicMarker;

		using Common::k_magic_marker;

		using typename Common::IntegerOfPlatform;

		// ----------------

		inline static auto exchange_track_node_list(
			InputBinaryStreamView &                data,
			List<typename Definition::TrackNode> & value_list
		) -> Void {
			exchange_list_size(data, value_list, &exchange_size_fixed<IntegerU32>);
			for (auto & value : value_list) {
				exchange_floater_fixed<FloaterS32>(data, value.time);
				exchange_floater_fixed<FloaterS32>(data, value.low_value);
				exchange_floater_fixed<FloaterS32>(data, value.high_value);
				exchange_integer_fixed<IntegerU32>(data, value.curve);
				exchange_integer_fixed<IntegerU32>(data, value.distribution);
			}
			return;
		}

		inline static auto exchange_trail(
			InputBinaryStreamView & data,
			Definition::Trail &     value
		) -> Void {
			auto ignored = Integer{0_i};
			exchange_integer_fixed<IntegerOfPlatform>(data, ignored);
			exchange_integer_fixed<IntegerU32>(data, value.maximum_point);
			exchange_floater_fixed<FloaterS32>(data, value.minimum_point_distance);
			exchange_integer_fixed<IntegerU32>(data, value.flag);
			if constexpr (check_version(t_version, {}, {true})) {
				exchange_integer_fixed<IntegerU32>(data, ignored);
			}
			for (auto & index : SizeRange{5_sz}) {
				exchange_integer_fixed<IntegerOfPlatform>(data, ignored);
				exchange_integer_fixed<IntegerOfPlatform>(data, ignored);
			}
			if constexpr (check_version(t_version, {VersionPlatform::Constant::desktop(), VersionPlatform::Constant::television()}, {})) {
				exchange_string_block<IntegerU32>(data, value.image);
			}
			if constexpr (check_version(t_version, {VersionPlatform::Constant::mobile()}, {})) {
				exchange_integer_fixed<IntegerU32>(data, value.image);
			}
			if constexpr (check_version(t_version, {VersionPlatform::Constant::television()}, {})) {
				exchange_string_block<IntegerU32>(data, value.image_resource);
			}
			exchange_track_node_list(data, value.width_over_length);
			exchange_track_node_list(data, value.width_over_time);
			exchange_track_node_list(data, value.alpha_over_length);
			exchange_track_node_list(data, value.alpha_over_time);
			exchange_track_node_list(data, value.duration);
			return;
		}

		// ----------------

		inline static auto process_whole(
			InputBinaryStreamView & data,
			Definition::Trail &     value
		) -> Void {
			data.read_constant(k_magic_marker);
			exchange_trail(data, value);
			return;
		}

		// ----------------

		inline static auto process(
			InputBinaryStreamView & data_,
			Definition::Trail &     value
		) -> Void {
			M_use_split_stream_of(data);
			restruct_instance(value);
			return process_whole(data, value);
		}

	};

}
