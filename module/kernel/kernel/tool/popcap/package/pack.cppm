module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.popcap.package.pack;
import twinning.kernel.utility;
import twinning.kernel.tool.popcap.package.version;
import twinning.kernel.tool.popcap.package.definition;
import twinning.kernel.tool.popcap.package.structure;
import twinning.kernel.tool.popcap.package.common;
import twinning.kernel.tool.popcap.package.xctd;
import twinning.kernel.tool.data.compression.deflate.common;
import twinning.kernel.tool.data.compression.deflate.compress;

export namespace Twinning::Kernel::Tool::Popcap::Package {

	template <auto t_version> requires (check_version(t_version, {}, {}))
	struct Pack :
		Common<t_version> {

		using Common = Common<t_version>;

		using typename Common::Definition;

		// ----------------

		inline static auto process_package(
			OutputBinaryStreamView &    data,
			Definition::Package const & definition,
			Path const &                resource_directory
		) -> Void {
			data.write_constant(Structure::k_magic_marker);
			data.write_constant(cast_box<Structure::VersionNumber>(t_version.number));
			auto information_structure = Structure::Information<t_version>{};
			information_structure.resource_information.resize(definition.resource.size());
			auto information_size = binary_size_of(Structure::ResourceInformationListStateFlag<t_version>::done);
			for (auto & resource_index : SizeRange{definition.resource.size()}) {
				auto & resource_definition = definition.resource[resource_index];
				auto & resource_information_structure = information_structure.resource_information[resource_index];
				Common::check_path(resource_definition.path);
				resource_information_structure.path = StringBlock8{resource_definition.path.emit_windows()};
				assert_test(resource_information_structure.path.value.size() <= 255_sz);
				resource_information_structure.time = cast_box<IntegerU64>(resource_definition.time);
				information_size += binary_size_of(Structure::ResourceInformationListStateFlag<t_version>::next);
				information_size += binary_size_of(resource_information_structure);
			}
			auto information_data = data.split_forward(information_size);
			auto resource_data_container = Binary{};
			for (auto & resource_index : SizeRange{definition.resource.size()}) {
				auto & resource_definition = definition.resource[resource_index];
				auto & resource_information_structure = information_structure.resource_information[resource_index];
				auto   resource_path = resource_directory.push(resource_definition.path);
				auto resource_size = Storage::size_file(resource_path);
				assert_test(resource_size <= 0xFFFFFFFF_sz);
				if constexpr (Common::is_console) {
					// The prefix counts only the zero bytes. An aligned cursor gets a full unit.
					auto alignment = Common::alignment(resource_definition.path);
					auto padding = alignment - (data.position() + 2_sz) % alignment;
					data.write(cast_box<IntegerU16>(padding));
					data.write_space(padding, k_null_byte);
				}
				if constexpr (t_version.compress_resource_data) {
					auto compress = k_true;
					if constexpr (t_version.platform == VersionPlatform::Constant::ps3()) {
						// Zero in the original-size field denotes a stored entry, including empty files.
						compress = resource_definition.compress && resource_size != 0_sz;
						resource_information_structure.size_original = 0_iu32;
					}
					if (compress) {
						auto resource_data = use_binary_buffer(resource_data_container, resource_size);
						Storage::read_file(resource_path, 0_sz, resource_data);
						auto resource_offset = data.position();
						Data::Compression::Deflate::Compress::process(as_left(like_binary_stream<StreamMode::Constant::input()>(data, resource_data)), data, Data::Compression::Deflate::Container::Constant::zlib(), 9_i, 15_i, 9_i, Data::Compression::Deflate::StrategyMode::Constant::default_mode());
						assert_test(data.position() - resource_offset <= 0xFFFFFFFF_sz);
						resource_information_structure.size = cast_box<IntegerU32>(data.position() - resource_offset);
						resource_information_structure.size_original = cast_box<IntegerU32>(resource_size);
						continue;
					}
				}
				Storage::read_file(resource_path, 0_sz, data.split_forward(resource_size).view());
				resource_information_structure.size = cast_box<IntegerU32>(resource_size);
			}
			for (auto & element : information_structure.resource_information) {
				information_data.write(Structure::ResourceInformationListStateFlag<t_version>::next);
				information_data.write(element);
			}
			information_data.write(Structure::ResourceInformationListStateFlag<t_version>::done);
			return;
		}

		// ----------------

		inline static auto process(
			OutputBinaryStreamView &    data_,
			Definition::Package const & definition,
			Path const &                resource_directory
		) -> Void {
			M_use_split_stream_of(data);
			if constexpr (Common::is_console) {
				data = OutputBinaryStreamView{data.view()};
			}
			process_package(data, definition, resource_directory);
			if constexpr (t_version.platform == VersionPlatform::Constant::xbox_360()) {
				if (definition.xctd.has()) {
					Xctd::encode(data, definition.xctd.get());
				}
			}
			return;
		}

	};

}
