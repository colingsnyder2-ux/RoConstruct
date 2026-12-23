// =============================================================================
// ContactManager_getFastHit.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/ContactManager_getFastHit.cpp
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
		float magnitude() const { return sqrtf(x * x + y * y + z * z); }
		Vector3& operator=(const Vector3& v) { x = v.x; y = v.y; z = v.z; return *this; }
		Vector3 operator-(const Vector3& v) const { return Vector3(x - v.x, y - v.y, z - v.z); }
		Vector3 operator+(const Vector3& v) const { return Vector3(x + v.x, y + v.y, z + v.z); }
		Vector3 operator*(float s) const { return Vector3(x * s, y * s, z * s); }
	};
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
	class Vector3int32 { public: int x, y, z; Vector3int32() {} Vector3int32(const Vector3int32& v) : x(v.x), y(v.y), z(v.z) {} };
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
	class Extents {
	public:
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
		// INFERRED: private (mangled ABE in the original symbol)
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
}
