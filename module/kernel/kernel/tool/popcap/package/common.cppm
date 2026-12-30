module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.popcap.package.common;
import twinning.kernel.utility;
import twinning.kernel.tool.popcap.package.version;
import twinning.kernel.tool.popcap.package.definition;
import twinning.kernel.tool.popcap.package.structure;

export namespace Twinning::Kernel::Tool::Popcap::Package {

	template <auto t_version> requires (check_version(t_version, {}, {}))
	struct Common {

		using Definition = Definition<t_version>;

		inline static constexpr auto is_console = t_version.platform != VersionPlatform::Constant::generic();

		inline static auto check_path(
			Path const & path
		) -> Void {
			assert_test(path.type() == Storage::PathType::Constant::detached());
			assert_test(!path.segment().empty());
			for (auto & segment : path.segment()) {
				assert_test(segment != "."_sv && segment != ".."_sv);
				assert_test(!Range::has(segment, StringUtility::k_null_character));
			}
			return;
		}

		inline static auto alignment(
			Path const & path
		) -> Size {
			if constexpr (t_version.platform == VersionPlatform::Constant::xbox_360()) {
				auto extension = path.extension();
				if (extension.has()) {
					StringUtility::as_lower_case(extension.get().as_view());
					if (extension.get() == "ptx"_sv) {
						return 4096_sz;
					}
				}
			}
			return 8_sz;
		}

	};

}
