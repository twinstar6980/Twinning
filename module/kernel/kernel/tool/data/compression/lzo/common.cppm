module;

#include "kernel/common.hpp"

export module twinning.kernel.tool.data.compression.lzo.common;
import twinning.kernel.utility;

export namespace Twinning::Kernel::Tool::Data::Compression::Lzo {

	M_enumeration(
		M_wrap(Container),
		M_wrap(
			none,
		),
	);

	M_enumeration(
		M_wrap(Series),
		M_wrap(
			v1,
			v1a,
			v1b,
			v1c,
			v1f,
			v1x,
			v1y,
			v1z,
			v2a,
		),
	);

	M_enumeration(
		M_wrap(Algorithm),
		M_wrap(
			v1,
			v999,
		),
	);

	// ----------------

	struct Common {

	};

}
