// native-flags: /I{headers}/_scratch_misc /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_spatial
// NOT BYTE-EXACT: 185 B vs 184 B; first divergence at insn 1 (00659b64): exe keeps the level& in ebx and the loop copy in ebp (we swap them, [ebp] needs a disp8), and multiplies the cell counts z,y,x (ours loads x first).
// 2008-06 free function RBX::sub_00659b60 (inactive evidence): grid-level search. Starting at level 0, bump the level while the
// min/max cell box holds more than 100 cells, the level stays below spatialHashLevels - 1, and not (anchored primitive whose
// level cell size equals the global 009625b4). Scratch SpatialHash2008.h copy adds a friend declaration for it.
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"
#include "util/Extents.h"

namespace RBX
{
	int spatialHashAnchoredSize = 0; // 009625b4 INFERRED name (int read by fild; unknown meaning)

	void sub_00659b60(int& level, Primitive* prim, const Extents& extents, Vector3int32& lo, Vector3int32& hi)
	{
		level = 0;
		SpatialHash::computeMinMax(0, extents, lo, hi);
		while ((hi.z - lo.z + 1) * (hi.y - lo.y + 1) * (hi.x - lo.x + 1) > 100)
		{
			int l = level;
			if (l >= spatialHashLevels - 1)
				break;
			if (prim->getAnchor() && (float)(SpatialHash::gridSize << l) == (float)spatialHashAnchoredSize)
				break;
			level = ++l;
			SpatialHash::computeMinMax(l, extents, lo, hi);
		}
	}
}
