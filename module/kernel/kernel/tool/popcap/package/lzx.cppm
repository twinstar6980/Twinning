module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.popcap.package.lzx;
import twinning.kernel.utility;

export namespace Twinning::Kernel::Tool::Popcap::Package {

	// One verbatim LZX block per frame. Fixed canonical trees let us encode
	// directly into a bounded packet without buffering a token stream.
	struct LzxEncoder {

		std::vector<ZIntegerU32> previous = std::vector<ZIntegerU32>(65536);
		std::vector<ZIntegerU8> packet{};
		ZIntegerU32 bits{};
		ZIntegerU32 pending{};

		auto put(
			ZIntegerU32 value,
			ZIntegerU32 width
		) -> Void {
			// LZX writes the most significant bit first in little-endian words.
			bits = (bits << width) | (value & ((1u << width) - 1u));
			pending += width;
			if (pending >= 16) {
				pending -= 16;
				packet.push_back(static_cast<ZIntegerU8>(bits >> pending));
				packet.push_back(static_cast<ZIntegerU8>(bits >> (pending + 8)));
			}
			return;
		}

		auto tree(
			ZIntegerU32 count,
			ZIntegerU32 code,
			ZIntegerU32 suffix,
			ZIntegerU32 suffix_code,
			ZBoolean    first
		) -> Void {
			// Two-bit pretree for length deltas 0, 8, 9 and 10 (modulo 17).
			for (auto i = 0u; i < 20; ++i) {
				put(i == 0 || (8 <= i && i <= 10) ? 2u : 0u, 4);
			}
			for (auto i = 0u; i < count; ++i) {
				put(first ? code : 0u, 2);
			}
			for (auto i = 0u; i < suffix; ++i) {
				put(first ? suffix_code : 0u, 2);
			}
			return;
		}

		auto encode(
			std::span<ZIntegerU8 const> group,
			ZIntegerU32                 start
		) -> Void {
			packet.clear();
			bits = 0;
			pending = 0;
			auto first = start == 0;
			if (first) {
				for (auto & position : previous) {
					position = 0;
				}
				put(0, 1); // no x86 translation
			}
			auto end = static_cast<ZIntegerU32>(group.size());
			put(1, 3);
			put((end - start) >> 8, 16);
			put(end - start, 8);
			// 512 nine-bit symbols (256 literals and 32 distance slots).
			tree(256, 1, 0, 0, first);
			tree(256, 1, 16, 0, first);
			// Lengths 9..15 use seven bits, lengths 16..257 use eight.
			tree(7, 3, 242, 2, first);
			for (auto i = start; i < end;) {
				auto length = 0u;
				auto distance = 0u;
				if (end - i >= 3) {
					auto key = (ZIntegerU32{group[i]} << 16) | (ZIntegerU32{group[i + 1]} << 8) | group[i + 2];
					auto & slot = previous[(key * 2654435761u) >> 16];
					if (slot && i - slot + 1 <= 65533) {
						distance = i - slot + 1;
						while (length < 257 && length < end - i && group[i + length] == group[i + length - distance]) {
							++length;
						}
					}
					slot = i + 1;
				}
				if (length < 3) {
					put(group[i++], 9);
					continue;
				}
				auto offset = distance + 2;
				auto extra = 0u;
				while ((offset >> extra) >= 4) {
					++extra;
				}
				auto position = (extra * 2) + (offset >> extra);
				put(256 + position * 8 + std::min(length - 2, 7u), 9);
				if (length >= 9) {
					put(length < 16 ? length - 9 : length - 2, length < 16 ? 7u : 8u);
				}
				put(offset, extra);
				i += length;
			}
			if (pending != 0) {
				put(0, 16 - pending);
			}
			return;
		}

	};

}
