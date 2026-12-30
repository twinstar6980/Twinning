module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.popcap.package.version;
import twinning.kernel.utility;

export namespace Twinning::Kernel::Tool::Popcap::Package {

	M_enumeration(
		M_wrap(VersionPlatform),
		M_wrap(
			generic,
			ps3,
			xbox_360,
		),
	);

	// ----------------

	M_record_of_map(
		M_wrap(Version),
		M_wrap(
			(Integer) number,
			(Boolean) compress_resource_data,
			(VersionPlatform) platform,
		),
	);

	using VersionPackage = ValuePackage<
		Version{.number = 0_i, .compress_resource_data = k_false, .platform = VersionPlatform::Constant::generic()},
		Version{.number = 0_i, .compress_resource_data = k_true, .platform = VersionPlatform::Constant::generic()},
		Version{.number = 0_i, .compress_resource_data = k_true, .platform = VersionPlatform::Constant::ps3()},
		Version{.number = 0_i, .compress_resource_data = k_false, .platform = VersionPlatform::Constant::xbox_360()}
	>;

	// ----------------

	inline constexpr auto check_version(
		Version const &                               it,
		std::initializer_list<Integer::Value> const & number,
		std::initializer_list<Boolean::Value> const & compress_resource_data
	) -> ZBoolean {
		auto result = true;
		result &= VersionPackage::has(it);
		result &= (number.size() < 1 || *(number.begin() + 0) <= it.number.value) && (number.size() < 2 || *(number.begin() + 1) > it.number.value);
		result &= (compress_resource_data.size() == 0 || Range::has(compress_resource_data, it.compress_resource_data.value));
		return result;
	}

}
