// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// 00660180 RBX::Units::kmsAccelerationToRbx as its own unit (no afx prelude, so no extra ATL/MFC data defs). Same body as
// AppUnit660_2008Units.cpp (server-side rc.py exact there); the linked ToolMiscB copy loads the 20.0f constant as a double.
#include "util/Units.h"

namespace RBX
{
	G3D::Vector3 Units::kmsAccelerationToRbx(const G3D::Vector3& kmsAccel)   // 00660180
	{
		return kmsAccel * 20.0f;
	}
}
