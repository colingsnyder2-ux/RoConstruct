// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 SpatialHash helper 006594b0 (inactive): scales a position into the fractional grid units of `level`
// (gridSize << level cells per unit): returns the pair ((v + 1) * s, v * s). INFERRED name.
// PARKED: 94 B = target size, same loads and stores; only the x87 schedule of the six multiplies differs (target duplicates s
// with fld st(0) and uses fmulp st(n); here fmul st(3) with fxch). Rejected: (v*s, high*s) order (93 B), s * v operand order,
// named temporaries, component-wise construction (all 90-94 B, same schedule).
#include "v8world/SpatialHash2008.h"
#include <G3D/Vector3.h>
#include <utility>

namespace RBX
{
	std::pair<G3D::Vector3, G3D::Vector3> __cdecl sub_006594b0(int level, const G3D::Vector3& v)
	{
		G3D::Vector3 high = v + G3D::Vector3(1, 1, 1);
		float s = (float)(SpatialHash::gridSize << level);
		return std::make_pair(high * s, v * s);
	}
}
