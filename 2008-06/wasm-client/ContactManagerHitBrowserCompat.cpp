// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 ContactManager::getFastHit 0060d2d0 and getSlowHit 0060cd60, compiled against the real headers
// (v8world/ContactManager.h, SpatialHash.h, Primitive.h). Same bodies as native-classes/ContactManagerHit2008.cpp,
// whose self-contained MSVC-layout stand-in types (Ray with a vptr, spatialHash at +0, Primitive slot-3 getRadius)
// read garbage under the Wasm32 ABI, so every ray (humanoid floor, mouse hit, tools) missed.
#include "v8world/ContactManager.h"
#include "v8world/SpatialHash.h"
#include "v8world/Primitive.h"
#include "util/Extents.h"
#include <algorithm>

// SpatialHash 2008 statics (SpatialHashGridHelpers.cpp); v8world/SpatialHash.h does not declare the level forms.
extern "C" RBX::Vector3int32 _ZN3RBX11SpatialHash14realToHashGridEiRKN3G3D7Vector3E(int level, const G3D::Vector3& v);
extern "C" RBX::Extents _ZN3RBX11SpatialHash21hashGridToRealExtentsEiRKN3G3D7Vector3E(int level, const G3D::Vector3& v);

namespace RBX {

Primitive* ContactManager::getFastHit(const G3D::Ray& ray, const G3D::Array<const Primitive*>* ignore,
                                      const HitTestFilter* filter, G3D::Vector3& hitPoint, bool& hitSurface, bool& blocked) const
{
	G3D::Array<Primitive*> found;
	Vector3int32 grid = _ZN3RBX11SpatialHash14realToHashGridEiRKN3G3D7Vector3E(0, ray.origin);
	float maxDistance = (std::min)(5000.0f, ray.direction.magnitude());
	G3D::Ray unitRay = ray.unit();
	do {
		found.resize(0, false);
		spatialHash->getPrimitivesInGrid(grid, found);
		Primitive* hit = getSlowHit(found, unitRay, ignore, filter, hitPoint, maxDistance, hitSurface, blocked);
		if (hit) {
			G3D::Vector3 gridCenter((float)grid.x, (float)grid.y, (float)grid.z);
			Extents extents = _ZN3RBX11SpatialHash21hashGridToRealExtentsEiRKN3G3D7Vector3E(0, gridCenter);
			if (extents.fuzzyContains(hitPoint, 0.001f))
				return hit;
		}
	} while (spatialHash->getNextGrid(grid, unitRay, maxDistance));
	return NULL;
}

Primitive* ContactManager::getSlowHit(const G3D::Array<Primitive*>& found, const G3D::Ray& unitRay,
                                      const G3D::Array<const Primitive*>* ignore, const HitTestFilter* filter,
                                      G3D::Vector3& hitPoint, float maxDistance, bool& hitSurface, bool& blocked) const
{
	float stopDist = maxDistance;
	float bestDist = maxDistance;
	blocked = false;
	hitSurface = false;
	Primitive* best = NULL;
	for (int i = 0; i < found.size(); i++) {
		Primitive* p = found[i];
		bool notIgnored = !ignore || !ignore->contains(p);
		HitTestFilter::Result r = filter ? filter->filterResult(p) : HitTestFilter::INCLUDE_PRIM;
		if (notIgnored && r != HitTestFilter::IGNORE_PRIM) {
			G3D::Vector3 c = p->getCoordinateFrame().translation;
			float t = unitRay.direction.dot(c - unitRay.origin);
			G3D::Vector3 closest = unitRay.origin + unitRay.direction * t;
			if ((c - closest).magnitude() <= p->getRadius()) {
				G3D::Vector3 hit(0, 0, 0);
				bool ins;
				if (p->hitTest(unitRay, hit, ins)) {
					float tt = unitRay.direction.dot(hit - unitRay.origin);
					if (tt > 0.0f) {
						if (r == HitTestFilter::STOP_TEST) {
							if (tt < stopDist) { stopDist = tt; blocked = true; }
						} else if (tt < bestDist) {
							bestDist = tt;
							hitSurface = ins;
							hitPoint = hit;
							best = p;
						}
					}
				}
			}
		}
	}
	if (blocked && best && stopDist > bestDist)
		blocked = false;
	return best;
}

} // namespace RBX
