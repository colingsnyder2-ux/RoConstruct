// 2008-06 native rows of the original ContactManager unit (0060cae0..0060dd5f) that need no ContactManager, Primitive
// or World layout (inactive): getHit(Ray, vector*, ...) 0060db10, intersectingOthers(Array, float) 0060dc10 and
// intersectingOthers(Primitive*, float) 0060dcd0, plus the G3D::Array<Contact*> resize / append instances 0060cfd0 /
// 0060d0d0 (used there by onPrimitiveGeometryTypeChanged 0060d8e0), and the World callers getHit(Ray, Array*, ...)
// 0060d6e0, onNewPair 0060d8b0 and onPrimitiveGeometryTypeChanged 0060d8e0 (World members from World2008.h), against native-headers/v8world/ContactManager2008.h. Verified by tests/record_native_contact_unit2008.py.
// Contact2008.h builds on the native 2008 Edge (AppUnit658/Edge.h -> IPipelined2008.h), shared with Primitive2008.h.
#include <algorithm>
#include "v8world/ContactManager2008.h"
#include "v8world/Contact2008.h"
#include "leaves2008/BlockBlockContact2008.h"
#include "v8world/Geometry2008.h"
#include "v8world/Primitive2008.h"

// World::update 005e9520, insertContact 005e9260 and destroyContact 005e9280 (called by getHit 0060d6e0, onNewPair
// 0060d8b0 and onPrimitiveGeometryTypeChanged 0060d8e0) are declared by the native World2008.h.
#include "v8world/World2008.h"

// SpatialHash::onPrimitiveExtentsChanged 0065abd0 for the 0060cc50 forwarder.
#include "v8world/SpatialHash2008.h"

// G3D vendor template members the original emits in this unit (evidence names 0060cfd0 / 0060d0d0).
template void G3D::Array<RBX::Contact*>::resize(int, bool);
template void G3D::Array<RBX::Contact*>::append(RBX::Contact* const&);

namespace RBX
{
	// 0060cc50 (registry func_0060cc50; donor ContactManager::onPrimitiveExtentsChanged): `mov ecx, [ecx]` (spatialHash
	// +0x0) and a tail jump to SpatialHash::onPrimitiveExtentsChanged 0065abd0; callers World 005e91c0 / 005e91d0.
	void ContactManager::onPrimitiveExtentsChanged(Primitive* p)
	{
		spatialHash->onPrimitiveExtentsChanged(p);
	}

	// 0060d630
	bool ContactManager::intersectingOthers(Primitive* check, const std::set<Primitive*>& checkSet, float overlapIgnored)
	{
		for (Contact* cur = check->getFirstContact(); cur != NULL; cur = check->getNextContact(cur))
		{
			if (checkSet.find(cur->otherPrimitive(check)) == checkSet.end() && cur->computeIsColliding(overlapIgnored))
				return true;
		}
		return false;
	}

	// 0060d770
	Contact* ContactManager::createContact(Primitive* p0, Primitive* p1)
	{
		Geometry::GeometryType type0 = p0->getGeometry()->getGeometryType();
		Geometry::GeometryType type1 = p1->getGeometry()->getGeometryType();

		if (type0 > type1)
			std::swap(p0, p1);

		type0 = p0->getGeometry()->getGeometryType();
		type1 = p1->getGeometry()->getGeometryType();

		switch (type0)
		{
		case Geometry::GEOMETRY_BALL:
			switch (type1)
			{
			case Geometry::GEOMETRY_BALL:
				return new BallBallContact(p0, p1);
			case Geometry::GEOMETRY_BLOCK:
				return new BallBlockContact(p0, p1);
			}
		case Geometry::GEOMETRY_BLOCK:
			return new BlockBlockContact(p0, p1);
		default:
			return NULL;
		}
	}

	// 0060d6e0. PARKED near miss (141 bytes against 139): the target keeps `stopped` in the dead stack slot of the
	// `inside` argument ([esp+0x20], after `inside` is loaded into ebx), this build adds a push ecx slot ([esp+0xf]);
	// every call, constant and branch agrees. Rejected: declaring `stopped` before world->update() (same 141 bytes);
	// the openrbx `if (stopped) ... else if (fastHit) return fastHit;` shape (141); the sibling ContactUnit2008
	// /fp:fast flags line (141; it did make G3D::Array<const Primitive*>::resize 005cc9a0 exact). Three trials: parked.
	Primitive* ContactManager::getHit(const G3D::Ray& worldRay, const G3D::Array<const Primitive*>* ignorePrim,
		const HitTestFilter* filter, G3D::Vector3& hitPoint, bool& inside) const
	{
		world->update();

		bool stopped;
		Primitive* fastHit = getFastHit(worldRay, ignorePrim, filter, hitPoint, inside, stopped);

		if (stopped)
			fastHit = NULL;

		if (!fastHit)
		{
			hitPoint = G3D::Vector3::zero();
			inside = false;
		}
		return fastHit;
	}

#ifdef CONTACTMANAGER_HEADER_DECLARES_ONRELEASEPAIR
	// 0060cc00 (registry placeholder func_0060cc00; `ret 8`, callers SpatialHash 0065a92e / 0065abba, the pair release
	// path beside onNewPair 0060d8b0): donor ContactManager::onReleasePair with the 2008 NULL test: Primitive::getContact
	// 005e7d30, then World::destroyContact 005e9280 through world (+0x4). GUARDED: v8world/ContactManager2008.h does not
	// declare it (header proposal `void onReleasePair(Primitive* p0, Primitive* p1);` after onNewPair). A scratch build
	// with that line is byte-identical (38 bytes, relocs masked).
	void ContactManager::onReleasePair(Primitive* p0, Primitive* p1)
	{
		if (Contact* contact = Primitive::getContact(p0, p1))
			world->destroyContact(contact);
	}
#endif

	// 0060d8b0
	void ContactManager::onNewPair(Primitive* p0, Primitive* p1)
	{
		Contact* contact = createContact(p0, p1);
		world->insertContact(contact);
	}

	// 0060d8e0. Same 278 bytes; not counted while identity-registry names 0060cfd0 / 0060d0d0 Array<void const*>
	// resize / append (library replay) and binds Array<Contact*>::resize(int, bool) to 005025c0 (registry proposal).
	void ContactManager::onPrimitiveGeometryTypeChanged(Primitive* p)
	{
		G3D::Array<Contact*> newContacts;

		for (Contact* cur = p->getFirstContact(); cur != NULL; cur = p->getFirstContact())
		{
			newContacts.push_back(createContact(cur->getPrimitive(0), cur->getPrimitive(1)));
			world->destroyContact(cur);
		}

		for (int i = 0; i < newContacts.size(); i++)
			world->insertContact(newContacts[i]);
	}

	// 0060db10
	Primitive* ContactManager::getHit(const G3D::Ray& worldRay, const std::vector<const Primitive*>* ignorePrim,
		const HitTestFilter* filter, G3D::Vector3& hitPoint, bool& inside) const
	{
		G3D::Array<const Primitive*> tempIgnore;
		tempIgnore = *ignorePrim;
		return getHit(worldRay, &tempIgnore, filter, hitPoint, inside);
	}

	// 0060dc10
	bool ContactManager::intersectingOthers(const G3D::Array<Primitive*>& check, float overlapIgnored)
	{
		std::set<Primitive*> checkSet(check.begin(), check.end());
		for (int i = 0; i < check.size(); i++)
		{
			if (intersectingOthers(check[i], checkSet, overlapIgnored))
				return true;
		}
		return false;
	}

	// 0060dcd0
	bool ContactManager::intersectingOthers(Primitive* check, float overlapIgnored)
	{
		std::set<Primitive*> checkSet;
		checkSet.insert(check);
		return intersectingOthers(check, checkSet, overlapIgnored);
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class G3D::Array<RBX::Contact *>;
template class G3D::Array<RBX::Primitive const *>;
template class std::_Tree<std::_Tset_traits<RBX::Primitive *,std::less<RBX::Primitive *>,std::allocator<RBX::Primitive *>,0> >;
template class std::allocator<RBX::Primitive *>;
template class std::allocator<std::_Tree_nod<std::_Tset_traits<RBX::Primitive *,std::less<RBX::Primitive *>,std::allocator<RBX::Primitive *>,0> >::_Node *>;

// 2008-06 native ContactManager::getPrimitivesTouchingExtents 0060d140 (skeleton: mined analog src/2008-06/0060d140.cpp).
// ContactManager2008.h / SpatialHash2008.h are read-only; the copies under native-headers/_scratch_cm / _scratch_spatial add
// the `candidates` member (+0x8, the 0x14-byte object's G3D::Array) and the SpatialHash query (0065ac60) declarations.
#include "util/Extents.h"

namespace RBX
{
	void ContactManager::getPrimitivesTouchingExtents(const Extents& extents, const Primitive* ignore, G3D::Array<Primitive*>& found)
	{
		candidates.resize(0, false);
		spatialHash->getPrimitivesTouchingExtents(extents, ignore, candidates);

		for (int i = 0; i < candidates.size(); ++i)
		{
			const Extents& bounds = candidates[i]->getFastFuzzyExtents();
			if (!(extents.min().x > bounds.max().x) &&
				!(extents.min().y > bounds.max().y) &&
				!(extents.min().z > bounds.max().z) &&
				!(extents.max().y < bounds.min().y) &&
				!(extents.max().x < bounds.min().x) &&
				!(extents.max().z < bounds.min().z))
				found.append(candidates[i]);
		}
	}
}
