// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <algorithm>
#include <math.h>
#include "util/HitTestFilter.h"
#include <G3D/Array.h>
#include <G3D/Vector3.h>

extern void alignedFree(void*);

namespace G3D
{

	class Ray
	{
	public:
		// INFERRED: original Ray vtable 008282c4 slot 0 = Ray scalar-deleting dtor 00510780 (COL .?AVRay@G3D@@), so ~Ray is the first virtual.
		virtual ~Ray() {}

		Vector3 origin;
		Vector3 direction;
		Ray unit() const;
	};
}

using namespace G3D;

namespace RBX
{
	// INFERRED: RBX::Vector3int32 (the exe names it ?floor@Vector3int32@RBX@@SA?AV12@ABVVector3@G3D@@@Z at 006592b0)
	class Vector3int32
	{
	public:
		int x, y, z;

		Vector3int32() {}

		Vector3int32(const Vector3int32& v) : x(v.x), y(v.y), z(v.z) {}
	};
	class Primitive;

	class CoordinateFrame
	{
	public:
		float rot[9];
		Vector3 translation;
	}; // INFERRED: translation at +0x24 (0060ce20)

	class Extents
	{
	public:
		Vector3 low, high;

		Extents() {}

		Extents(const Extents& e) : low(e.low), high(e.high) {}

		bool fuzzyContains(const Vector3& point, float slop) const
		{
			return low.x - slop <= point.x && low.y - slop <= point.y && low.z - slop <= point.z &&
			       point.x <= high.x + slop && point.y <= high.y + slop && point.z <= slop + high.z;
		}
	};

	class SpatialHash
	{
	public:
		static Vector3int32 realToHashGrid(int level, const Vector3& v);
		static Extents hashGridToRealExtents(int level, const Vector3& v);
		void getPrimitivesInGrid(const Vector3int32& grid, Array<Primitive*>& found);
		bool getNextGrid(Vector3int32& grid, const Ray& ray, float maxDistance);
	};

	class ContactManager
	{
		SpatialHash* spatialHash;
		Primitive* getSlowHit(const Array<Primitive*>& found, const Ray& unitRay, const Array<const Primitive*>* ignore,
		    const HitTestFilter* filter, Vector3& hitPoint, float maxDistance, bool& hitSurface, bool& blocked) const;
		// INFERRED: private (mangled ABE in the original symbol)
		Primitive* getFastHit(const Ray& ray, const Array<const Primitive*>* ignore, const HitTestFilter* filter,
		    Vector3& hitPoint, bool& hitSurface, bool& blocked) const;
	};

	Primitive* ContactManager::getFastHit(const Ray& ray, const Array<const Primitive*>* ignore,
	    const HitTestFilter* filter, Vector3& hitPoint, bool& hitSurface, bool& blocked) const
	{
		Array<Primitive*> found;

		Vector3int32 grid = SpatialHash::realToHashGrid(0, ray.origin);

		float length = ray.direction.magnitude();
		float maxDistance = (std::min)(5000.0f, length);

		Ray unitRay = ray.unit();

		do
		{
			found.resize(0, false);
			spatialHash->getPrimitivesInGrid(grid, found);

			Primitive* hit = getSlowHit(found, unitRay, ignore, filter, hitPoint, maxDistance, hitSurface, blocked);

			if (hit != 0)
			{
				Vector3 gridCenter((float)grid.x, (float)grid.y, (float)grid.z);
				Extents extents = SpatialHash::hashGridToRealExtents(0, gridCenter);

				if (extents.fuzzyContains(hitPoint, 0.001f))
				{
					return hit;
				}
			}
		} while (spatialHash->getNextGrid(grid, unitRay, maxDistance));

		return 0;
	}
}
