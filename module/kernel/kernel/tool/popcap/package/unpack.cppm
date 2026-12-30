module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.popcap.package.unpack;
import twinning.kernel.utility;
import twinning.kernel.tool.popcap.package.version;
import twinning.kernel.tool.popcap.package.definition;
import twinning.kernel.tool.popcap.package.structure;
import twinning.kernel.tool.popcap.package.common;
import twinning.kernel.tool.popcap.package.xctd;
import twinning.kernel.tool.data.compression.deflate.common;
import twinning.kernel.tool.data.compression.deflate.uncompress;

export namespace Twinning::Kernel::Tool::Popcap::Package {

	template <auto t_version> requires (check_version(t_version, {}, {}))
	struct Unpack :
		Common<t_version> {

		using Common = Common<t_version>;

		using typename Common::Definition;

		// ----------------

		inline static auto process_package(
			InputBinaryStreamView & data,
			Definition::Package &   definition,
			Optional<Path> const &  resource_directory
		) -> Void {
			data.read_constant(Structure::k_magic_marker);
			data.read_constant(cast_box<Structure::VersionNumber>(t_version.number));
			auto information_structure = Structure::Information<t_version>{};
			{
				information_structure.resource_information.reserve(0_sz);
				while (k_true) {
					auto flag = data.read_of<IntegerU8>();
					if constexpr (Common::is_console) {
						flag &= Structure::ResourceInformationListStateFlag<t_version>::done;
					}
					if (flag == Structure::ResourceInformationListStateFlag<t_version>::done) {
						break;
					}
					assert_test(flag == Structure::ResourceInformationListStateFlag<t_version>::next);
					information_structure.resource_information.append();
					data.read(information_structure.resource_information.last());
				}
			}
			definition.resource.resize(information_structure.resource_information.size());
			auto resource_data_container = Binary{};
			for (auto & resource_index : SizeRange{information_structure.resource_information.size()}) {
				auto & resource_information_structure = information_structure.resource_information[resource_index];
				auto & resource_definition = definition.resource[resource_index];
				resource_definition.path = Path{resource_information_structure.path.value};
				Common::check_path(resource_definition.path);
				resource_definition.time = cast_box<Integer>(resource_information_structure.time);
				if constexpr (Common::is_console) {
					auto padding = cast_box<Size>(data.read_of<IntegerU16>());
					auto alignment = Common::alignment(resource_definition.path);
					assert_test(0_sz < padding && padding <= alignment);
					data.read_space(padding, k_null_byte);
					// Some Xbox 360 writers align textures like ordinary files.
					assert_test(data.position() % (padding <= 8_sz ? 8_sz : alignment) == 0_sz);
				}
				auto resource_data = data.split_forward(cast_box<Size>(resource_information_structure.size));
				auto content = resource_data.view();
				if constexpr (t_version.compress_resource_data) {
					auto resource_size_original = cast_box<Size>(resource_information_structure.size_original);
					auto compress = k_true;
					if constexpr (t_version.platform == VersionPlatform::Constant::ps3()) {
						compress = resource_size_original != 0_sz;
						resource_definition.compress = compress;
					}
					if (compress) {
						// A Deflate match expands at most 258 bytes from two bits.
						assert_test(resource_size_original <= resource_data.size() * 1032_sz);
						// Even an empty generic zlib entry needs a non-null output buffer.
						auto resource_data_original = use_binary_buffer(resource_data_container, Math::maximum(1_sz, resource_size_original));
						auto resource_data_original_stream = like_binary_stream<StreamMode::Constant::output()>(data, resource_data_original);
						Data::Compression::Deflate::Uncompress::process(resource_data_original_stream, resource_data, Data::Compression::Deflate::Container::Constant::zlib(), 15_i);
						assert_test(resource_data.full() && resource_data_original_stream.position() == resource_size_original);
						content = resource_data_original.head(resource_size_original);
					}
				}
				if (resource_directory.has()) {
					auto resource_path = resource_directory.get().push(resource_definition.path);
					if (!Storage::exist_file(resource_path)) {
						Storage::create_file(resource_path);
					}
					Storage::resize_file(resource_path, content.size());
					Storage::write_file(resource_path, 0_sz, content);
				}
			}
			return;
		}

		// ----------------

		inline static auto process(
			InputBinaryStreamView & data_,
			Definition::Package &   definition,
			Optional<Path> const &  resource_directory
		) -> Void {
			M_use_split_stream_of(data);
			restruct_instance(definition);
			if constexpr (Common::is_console) {
				data = InputBinaryStreamView{data.view()};
			}
			if constexpr (t_version.platform == VersionPlatform::Constant::xbox_360()) {
				if (Xctd::match(data)) {
					definition.xctd.set();
					auto raw = Xctd::decode(data, definition.xctd.get());
					auto stream = InputBinaryStreamView{raw.as_view()};
					process_package(stream, definition, resource_directory);
					assert_test(stream.full());
					return;
				}
			}
			process_package(data, definition, resource_directory);
			if constexpr (Common::is_console) {
				assert_test(data.full());
			}
			return;
		}

	};

}
