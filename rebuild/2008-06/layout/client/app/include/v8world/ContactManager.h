// ContactManager.h
// Declares ContactManager.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <set>
#include <vector>
#include <G3D/Vector3.h>
#include <G3D/Ray.h>
#include <G3D/Array.h>
#include "util/HitTestFilter.h"

namespace RBX
{
	class Contact;
	class Extents;
	class Primitive;
	class SpatialHash;
	class World;

	class ContactManager
	{

	private:
		static bool ignoreBool;                                                                // getHitLegacy 0060da00 passes it as `inside`
		SpatialHash* spatialHash;                                                              // +0x0
		World* world;                                                                          // +0x4
		G3D::Array<Primitive*> candidates;                                                     // +0x8 (INFERRED name; 0060d140 resize/append)

	private:
		Contact* createContact(Primitive* p0, Primitive* p1);                                  // 0060d770 (evidence name)
		Primitive* getFastHit(const G3D::Ray& worldRay, const G3D::Array<const Primitive*>* ignorePrim,
			const HitTestFilter* filter, G3D::Vector3& hitPointWorld, bool& inside, bool& stopped) const;   // 0060d2d0

	public:
		Primitive* getHit(const G3D::Ray& worldRay, const std::vector<const Primitive*>* ignorePrim,
			const HitTestFilter* filter, G3D::Vector3& hitPoint, bool& inside = ignoreBool) const;          // 0060db10
		Primitive* getHit(const G3D::Ray& worldRay, const G3D::Array<const Primitive*>* ignorePrim,
			const HitTestFilter* filter, G3D::Vector3& hitPoint, bool& inside = ignoreBool) const;          // 0060d6e0
		bool intersectingOthers(Primitive* check, const std::set<Primitive*>& checkSet, float overlapIgnored);   // 0060d630
		bool intersectingOthers(const G3D::Array<Primitive*>& check, float overlapIgnored);   // 0060dc10
		bool intersectingOthers(Primitive* check, float overlapIgnored);                      // 0060dcd0
		void onReleasePair(Primitive* p0, Primitive* p1);                                     // 0060cc00 (INFERRED name)
		void onNewPair(Primitive* p0, Primitive* p1);                                         // 0060d8b0 (evidence name)
		void onPrimitiveGeometryTypeChanged(Primitive* p);                                    // 0060d8e0 (evidence name)
		// 0060d140 (registry func_0060d140; donor ContactManager.h name and signature): World::createJoints 005ea4d0 passes
		// Primitive::getFastFuzzyExtents 005e7a50, the primitive itself and World::tempPrimitives (+0xf0).
		void getPrimitivesTouchingExtents(const Extents& extents, const Primitive* ignore, G3D::Array<Primitive*>& found);
		// 0060cc50 (registry func_0060cc50; donor name): `mov ecx, [ecx]` (spatialHash +0x0), `jmp` SpatialHash 0065abd0;
		// callers World::onPrimitiveExtentsChanged 005e91c0 and onAssemblyExtentsChanged 005e91d0.
		void onPrimitiveExtentsChanged(Primitive* p);
		// INFERRED: 0060cc60 (registry placeholder): `mov ecx, [ecx]`, `jmp` SpatialHash 0065abf0, same forwarder shape as 0060cc50;
		// the target passes a G3D::Array<Primitive*> (one stack arg, ret 4). Name not in the image.
		void onPrimitivesExtentsChanged(const G3D::Array<Primitive*>& primitives);
		// 0060cc30 / 0060cc40 (registry placeholders func_0060cc30 / func_0060cc40; donor ContactManager.h names): `mov ecx,
		// [ecx]` (spatialHash +0x0) and tail jumps to SpatialHash 0065a4e0 / 0065aac0; callers World::insertPrimitive 005e98f0
		// and removePrimitive 005ea8b0.
		void onPrimitiveAdded(Primitive* p);
		void onPrimitiveRemoved(Primitive* p);
		public:
		void doStats(void);
	public:
		ContactManager(World* value);
		~ContactManager(void);
		void stepWorld(const G3D::Array<Primitive*>& primitives);   // 0060cc60
		SpatialHash& getSpatialHash() { return *spatialHash; }
	private:
		RBX::Primitive * getSlowHit(G3D::Array<RBX::Primitive *> const &,G3D::Ray const &,G3D::Array<RBX::Primitive const *> const *,RBX::HitTestFilter const *,G3D::Vector3 &,float,bool &,bool &)const;
	public:
		RBX::Primitive * getHitLegacy(G3D::Ray const &,RBX::Primitive const *,RBX::HitTestFilter const *,G3D::Vector3 &,float &,float const &)const;
};
}
