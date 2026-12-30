module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.popcap.package.xctd;
import twinning.kernel.utility;
import twinning.kernel.dependency.lzma;
import twinning.kernel.tool.popcap.package.definition;
import twinning.kernel.tool.popcap.package.lzx;

export namespace Twinning::Kernel::Tool::Popcap::Package {

	// Xbox 360 stores the little-endian PAK inside independently seekable LZX groups.
	struct Xctd {

		inline static constexpr auto k_magic = 0x0FF512ED_iu32;
		inline static constexpr auto k_version = 0x01000000_iu32;
		inline static constexpr auto k_config = 0x00400022_iu32;
		inline static constexpr auto k_group = 128_sz * 1024_sz;
		inline static constexpr auto k_frame = 32_sz * 1024_sz;

		inline static auto match(
			InputBinaryStreamView const & data
		) -> Boolean {
			auto stream = InputBinaryStreamView{data.view(), 0_sz, BinaryStreamFlag::Constant::big_endian()};
			return stream.read_of<IntegerU32>() == k_magic;
		}

		inline static auto decode(
			InputBinaryStreamView & data,
			XctdHeader &            header
		) -> Binary {
			auto stream = InputBinaryStreamView{data.view(), 0_sz, BinaryStreamFlag::Constant::big_endian()};
			stream.read_constant(k_magic);
			stream.read_constant(k_version);
			header.header_word = cast_box<Integer>(stream.read_of<IntegerU32>());
			auto config = stream.read_of<IntegerU32>();
			header.config_high = cast_box<Integer>(config >> 24_sz);
			assert_test((config & 0x00C0003F_iu32) == k_config);
			auto count = cast_box<Size>((config >> 6_sz) & 0xFFFF_iu32);
			assert_test(count == 1_sz + (stream.size() - 1_sz) / k_group);
			auto directory = stream.split_forward(count * 4_sz);
			assert_test(stream.position() + 2_sz < Math::minimum(k_group, stream.size()));
			auto size = 0_sz;
			auto groups = stream.split_copy();
			for (auto & index : SizeRange{count}) {
				auto length = cast_box<Size>(directory.read_of<IntegerU32>());
				assert_test(length != 0_sz && length <= 0xFFFFFFFF_sz - size);
				auto group = groups.split_forward(Math::minimum(groups.rest(), k_group - groups.position() % k_group));
				// Validate lengths before allocating. An LZX match represents at
				// most 257 bytes using at least two bits (main and length codes).
				if (group.read_of<IntegerU16>() == 0_iu16) {
					assert_test(length <= group.rest());
				}
				else {
					assert_test(length <= group.rest() * 1028_sz);
				}
				size += length;
			}
			directory.set_position(0_sz);
			auto result = Binary{};
			result.resize(size);
			auto output = OutputBinaryStreamView{result.as_view()};
			auto decoder = Dependency::lzma::$LzxDecoder{};
			assert_test(decoder.Set_DictBits_and_Alloc(17) == 0);
			decoder.Set_WimMode(false);
			decoder.Set_KeepHistoryForNext(true);
			// 7-Zip requires 32 readable bytes beyond the end of each input packet.
			auto packet = Binary{65536_sz + 32_sz};
			for (auto & index : SizeRange{count}) {
				auto length = cast_box<Size>(directory.read_of<IntegerU32>());
				auto group = stream.split_forward(Math::minimum(stream.rest(), k_group - stream.position() % k_group));
				if (group.split_copy().read_of<IntegerU16>() == 0_iu16) {
					group.forward(2_sz);
					Range::assign_from(output.split_forward(length).view(), group.split_forward(length).view());
				}
				else {
					decoder.Set_KeepHistory(false);
					while (length != 0_sz) {
						auto packed = cast_box<Size>(group.read_of<IntegerU16>());
						assert_test(packed != 0_sz);
						Range::assign_from(packet.head(packed), group.split_forward(packed).view());
						// XCTD omits the alignment byte after an odd stored LZX block.
						if (packed % 2_sz != 0_sz) {
							packet[packed++] = k_null_byte;
						}
						Range::assign(packet.as_view().sub(packed, 32_sz), 0xFF_b);
						auto raw = Math::minimum(length, k_frame);
						auto status = decoder.Code_WithExceedReadWrite(unmake_pointer_unsafe<Dependency::lzma::$Byte>(packet.data()), packed.value, unmake_box<ZIntegerU32>(raw));
						assert_test(status == 0 && decoder.GetUnpackSize() == raw.value);
						std::memmove(unmake_pointer_unsafe<Dependency::lzma::$Byte>(output.current()), decoder.GetUnpackData(), raw.value);
						output.forward(raw);
						length -= raw;
						decoder.Set_KeepHistory(true);
					}
				}
				group.read_space(group.rest(), k_null_byte);
			}
			assert_test(output.full() && stream.full());
			data.forward(stream.position());
			return result;
		}

		inline static auto encode_group(
			LzxEncoder &             encoder,
			InputBinaryStreamView &  input,
			OutputBinaryStreamView & group
		) -> Void {
			auto length = 0_sz;
			while (length < input.rest()) {
				auto end = Math::minimum(length + k_frame, input.rest());
				encoder.encode({unmake_pointer_unsafe<ZIntegerU8>(input.current()), end.value}, unmake_box<ZIntegerU32>(length));
				auto size = make_box<Size>(encoder.packet.size());
				if (size + 2_sz > group.rest()) {
					break;
				}
				group.write(cast_box<IntegerU16>(size));
				std::memmove(unmake_pointer_unsafe<ZIntegerU8>(group.current()), encoder.packet.data(), size.value);
				group.forward(size);
				length = end;
			}
			// No non-final group may consume less input than a stored group.
			auto stored = Math::minimum(input.rest(), group.size() - 2_sz);
			if (length < stored || (length == stored && group.position() >= stored + 2_sz)) {
				group.set_position(0_sz);
				group.write_constant(0_iu16);
				Range::assign_from(group.split_forward(stored).view(), input.split_forward(stored).view());
			}
			else {
				input.forward(length);
			}
			return;
		}

		inline static auto encode(
			OutputBinaryStreamView & data,
			XctdHeader const &       header
		) -> Void {
			// Shift the inner PAK by its worst-case overhead. This keeps unread
			// bytes clear of the output without allocating another whole archive.
			auto bound = 1_sz + (data.position() + 15_sz) / (k_group - 6_sz);
			auto reserved = 16_sz + bound * 4_sz;
			assert_test(reserved + 2_sz < k_group);
			auto raw = data.view().sub(reserved + bound * 2_sz, data.position());
			std::memmove(unmake_pointer_unsafe<ZIntegerU8>(raw.data()), unmake_pointer_unsafe<ZIntegerU8>(data.view().data()), raw.size().value);
			auto input = InputBinaryStreamView{raw};
			auto stream = OutputBinaryStreamView{data.view(), 0_sz, BinaryStreamFlag::Constant::big_endian()};
			stream.write_constant(k_magic);
			stream.write_constant(k_version);
			stream.write(cast_box<IntegerU32>(header.header_word));
			auto config = stream.split_forward(4_sz);
			auto directory = stream.split_forward(bound * 4_sz);
			auto encoder = LzxEncoder{};
			auto buffer = Binary{k_group};
			auto count = 0_sz;
			while (!input.full()) {
				auto group = OutputBinaryStreamView{buffer.head(k_group - stream.position() % k_group), 0_sz, stream.flag()};
				auto start = input.position();
				encode_group(encoder, input, group);
				directory.write(cast_box<IntegerU32>(input.position() - start));
				Range::assign_from(stream.split_forward(group.position()).view(), group.split_taken().view());
				if (!input.full()) {
					stream.write_space(group.rest(), k_null_byte);
				}
				++count;
			}
			config.write((cast_box<IntegerU32>(cast_box<IntegerU8>(header.config_high)) << 24_sz) | k_config | (cast_box<IntegerU32>(count) << 6_sz));
			// Group zero shares its slot with the directory. Compact just that
			// group and keep every following group on its 128 KiB boundary.
			if (count != bound) {
				auto size = Math::minimum(stream.position(), k_group) - reserved;
				auto begin = 16_sz + count * 4_sz;
				auto buffer_data = unmake_pointer_unsafe<ZIntegerU8>(data.view().data());
				std::memmove(buffer_data + begin.value, buffer_data + reserved.value, size.value);
				if (count == 1_sz) {
					stream.set_position(begin + size);
				}
				else {
					Range::assign(data.view().sub(begin + size, reserved - begin), k_null_byte);
				}
			}
			data.set_position(stream.position());
			return;
		}

	};

}
