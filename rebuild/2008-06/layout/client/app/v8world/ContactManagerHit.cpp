// =============================================================================
// ContactManagerHit.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/ContactManagerHit.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include <algorithm>
#include <math.h>

extern void alignedFree(void*);

namespace G3D
{
	class Vector3 {
	public:
		float x, y, z;
		Vector3() {}
		Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
		Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}
		float dot(const Vector3& v) const { return x * v.x + y * v.y + z * v.z; }
		float magnitude() const { return sqrtf(x * x + y * y + z * z); }
		Vector3& operator=(const Vector3& v) { x = v.x; y = v.y; z = v.z; return *this; }
		Vector3 operator-(const Vector3& v) const { return Vector3(x - v.x, y - v.y, z - v.z); }
		Vector3 operator+(const Vector3& v) const { return Vector3(x + v.x, y + v.y, z + v.z); }
		Vector3 operator*(float s) const { return Vector3(x * s, y * s, z * s); }
	};
	class Vector3int32 { public: int x, y, z; Vector3int32() {} Vector3int32(const Vector3int32& v) : x(v.x), y(v.y), z(v.z) {} };
	template <class T>
	class Array {
	public:
		T* data;
		int num;
		int numAllocated;
		Array() { num = 0; numAllocated = 0; data = 0; }
		~Array() { alignedFree(data); }
		void resize(int n, bool shrinkIfNecessary);
	};
	class Ray {
	public:
		virtual void dummy();
		Vector3 origin;
		Vector3 direction;
		Ray unit() const;
		~Ray() {}
	};
}
using namespace G3D;

namespace RBX
{
	class Primitive;
	class HitTestFilter
	{
	public:
		enum Result { STOP_TEST = 0, IGNORE_PRIM = 1, INCLUDE_PRIM = 2 };   // INFERRED: 0060cd60 switch (0 stop, 1 skipped, 2 default when no filter)
		virtual Result filterResult(const Primitive* p) const = 0;
	};
	class CoordinateFrame { public: float rot[9]; Vector3 translation; };   // INFERRED: translation at +0x24 (0060ce20)
	class Primitive
	{
	public:
		virtual ~Primitive();
		virtual void v1();
		virtual void v2();
		virtual float getRadius() const;   // slot 3
		const CoordinateFrame& getCoordinateFrame() const;   // 005e82c0
		bool hitTest(const Ray& ray, Vector3& hit, bool& inside) const;   // 005e7f20
	};
	struct Extents {
		Vector3 low, high;
		Extents() {}
		Extents(const Extents& e) : low(e.low), high(e.high) {}
		bool fuzzyContains(const Vector3& point, float slop) const
		{
			return low.x - slop <= point.x && low.y - slop <= point.y && low.z - slop <= point.z && point.x <= high.x + slop &&
				point.y <= high.y + slop && point.z <= slop + high.z;
		}
	};
	class SpatialHash {
	public:
		static Vector3int32 realToHashGrid(int level, const Vector3& v);
		static Extents hashGridToRealExtents(int level, const Vector3& v);
		void getPrimitivesInGrid(const Vector3int32& grid, Array<Primitive*>& found);
		bool getNextGrid(Vector3int32& grid, const Ray& ray, float maxDistance);
	};
	class ContactManager {
		SpatialHash* spatialHash;
		Primitive* getSlowHit(const Array<Primitive*>& found, const Ray& unitRay, const Array<const Primitive*>* ignore,
			const HitTestFilter* filter, Vector3& hitPoint, float maxDistance, bool& hitSurface, bool& blocked) const;
	public:
		Primitive* getFastHit(const Ray& ray, const Array<const Primitive*>* ignore, const HitTestFilter* filter,
			Vector3& hitPoint, bool& hitSurface, bool& blocked) const;
	};

	Primitive* ContactManager::getFastHit(const Ray& ray, const Array<const Primitive*>* ignore, const HitTestFilter* filter,
		Vector3& hitPoint, bool& hitSurface, bool& blocked) const
	{
		Array<Primitive*> found;

		Vector3int32 grid = SpatialHash::realToHashGrid(0, ray.origin);

		float length = ray.direction.magnitude();
		float maxDistance = (std::min)(5000.0f, length);

		Ray unitRay = ray.unit();

		do {
			found.resize(0, false);
			spatialHash->getPrimitivesInGrid(grid, found);

			Primitive* hit = getSlowHit(found, unitRay, ignore, filter, hitPoint, maxDistance, hitSurface, blocked);

			if (hit != 0) {
				Vector3 gridCenter((float)grid.x, (float)grid.y, (float)grid.z);
				Extents extents = SpatialHash::hashGridToRealExtents(0, gridCenter);

				if (extents.fuzzyContains(hitPoint, 0.001f)) {
					return hit;
				}
			}
		} while (spatialHash->getNextGrid(grid, unitRay, maxDistance));

		return 0;
	}

	static inline const Primitive* const* findIgnored(const Array<const Primitive*>& a, const Primitive* p)
	{
		for (int i = 0; i < a.num; ++i) {
			if (a.data[i] == p)
				return a.data + i;
		}
		return a.data + a.num;
	}

	Primitive* ContactManager::getSlowHit(const Array<Primitive*>& primitives, const Ray& unitRay, const Array<const Primitive*>* ignorePrim,
		const HitTestFilter* filter, Vector3& hitPoint, float maxDistance, bool& inside, bool& stopped) const
	{
		float bestOffset = maxDistance;
		float stopOffset = maxDistance;
		Primitive* bestPrimitive = 0;

		stopped = false;
		inside = false;

		for (int i = 0; i < primitives.num; ++i) {
			Primitive* primitive = primitives.data[i];

			bool notIgnored;
			if (ignorePrim != 0)
				notIgnored = findIgnored(*ignorePrim, primitive) == ignorePrim->data + ignorePrim->num;
			else
				notIgnored = true;

			HitTestFilter::Result result;
			if (filter != 0)
				result = filter->filterResult(primitive);
			else
				result = HitTestFilter::INCLUDE_PRIM;

			if (notIgnored && result != HitTestFilter::IGNORE_PRIM) {
				Vector3 worldPos = primitive->getCoordinateFrame().translation;
				float radius = primitive->getRadius();

				float along = (worldPos - unitRay.origin).dot(unitRay.direction);

				if ((worldPos - (unitRay.origin + unitRay.direction * along)).magnitude() <= radius) {
					Vector3 thisHitPoint(0.0f, 0.0f, 0.0f);
					bool thisInside;

					if (primitive->hitTest(unitRay, thisHitPoint, thisInside)) {
						float distance = (thisHitPoint - unitRay.origin).dot(unitRay.direction);

						if (distance > 0.0f) {
							switch (result) {
								case HitTestFilter::STOP_TEST:
								if (distance < stopOffset) {
									stopped = true;
									stopOffset = distance;
								}
								break;

								case HitTestFilter::INCLUDE_PRIM:
								if (distance < bestOffset) {
									inside = thisInside;
									bestOffset = distance;
									hitPoint = thisHitPoint;
									bestPrimitive = primitive;
								}
								break;
							}
						}
					}
				}
			}
		}

		if (stopped && bestPrimitive != 0 && bestOffset < stopOffset) {
			stopped = false;
		}

		return bestPrimitive;
	}
}
