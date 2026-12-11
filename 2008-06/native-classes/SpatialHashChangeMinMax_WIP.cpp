// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_spatial
// 2008-06 native RBX::SpatialHash::changeMinMax 0065a5d0 (WIP, NOT byte-exact: the target was compiled with the callee bodies visible in the same TU,
// so grid.x/y are hoisted out of the k loop; the mined analog src/2008-06/0065a5d0.cpp is exact because it defines stand-in callees) (skeletons: mined analogs src/2008-06/0065a950.cpp / 0065a5d0.cpp / 006595d0.cpp).
// SpatialHash2008.h is read-only and lacks SpatialBox / changeMinMax / computeMinMax, so this unit includes the copy in
// native-headers/_scratch_spatial (original plus those declarations); drop the /I flag when the owner adds them.
#include "v8world/SpatialHash2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/Contact2008.h"
#include "v8world/ContactManager2008.h"
#include "util/Extents.h"
#include <algorithm>
#include <cmath>
#include <G3D/g3dmath.h>

namespace RBX
{
	// 0065a5d0
	void SpatialHash::changeMinMax(int level, Primitive* p, const SpatialBox& change, const SpatialBox& oldBox, const SpatialBox& newBox)
	{
		for (int i = change.low.x; i <= change.high.x; ++i) {
			for (int j = change.low.y; j <= change.high.y; ++j) {
				for (int k = change.low.z; k <= change.high.z; ++k) {
					Vector3int32 grid(i, j, k);
					bool inNew = newBox.contains(grid);
					bool inOld = oldBox.contains(grid);
					if (inNew) {
						if (!inOld)
							addNode(level, p, grid);
					} else if (inOld) {
						destroyNode(findNode(p, grid));
					}
				}
			}
		}
	}
}