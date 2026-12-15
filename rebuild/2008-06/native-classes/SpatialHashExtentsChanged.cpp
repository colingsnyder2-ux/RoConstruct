// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_spatial
// 2008-06 native RBX::SpatialHash::onPrimitiveExtentsChanged 0065a950 with its helpers changeMinMax 0065a5d0 and
// SpatialBox::unionOf 006595d0 (skeletons: mined analogs src/2008-06/0065a950.cpp / 0065a5d0.cpp / 006595d0.cpp).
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
	// 0065a950
	void SpatialHash::onPrimitiveExtentsChanged(Primitive* p, const Extents& fuzzyExtents)
	{
		int level = p->spatialNodes->level;
		Vector3int32 newMin;
		Vector3int32 newMax;
		computeMinMax(level, fuzzyExtents, newMin, newMax);
		if (newMin != p->oldSpatialMin || newMax != p->oldSpatialMax) {
			SpatialBox oldBox = *reinterpret_cast<const SpatialBox*>(&p->oldSpatialMin);
			p->oldSpatialMin = newMin;
			p->oldSpatialMax = newMax;
			const SpatialBox& newBox = *reinterpret_cast<const SpatialBox*>(&p->oldSpatialMin);
			if (oldBox.overlapsOrTouches(newBox)) {
				SpatialBox unionBox = SpatialBox::unionOf(oldBox, newBox);
				changeMinMax(level, p, unionBox, oldBox, newBox);
				releaseUnsharedContacts(p);
			} else {
				changeMinMax(level, p, oldBox, oldBox, newBox);
				releaseUnsharedContacts(p);
				changeMinMax(level, p, newBox, oldBox, newBox);
			}
		}
	}

	// 006595d0
}
