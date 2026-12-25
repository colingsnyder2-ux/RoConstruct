// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/ContactManager2008.h"
#include "leaves2008/BlockBlockContact2008.h"
#include "v8world/Primitive2008.h"

#include "v8world/World2008.h"

#include "v8world/SpatialHash2008.h"

namespace RBX
{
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

	void ContactManager::getPrimitivesTouchingExtents(
	    const Extents& extents, const Primitive* ignore, G3D::Array<Primitive*>& found)
	{
		candidates.resize(0, false);
		spatialHash->getPrimitivesTouchingExtents(extents, ignore, candidates);

		for (int i = 0; i < candidates.size(); ++i)
		{
			const Extents& bounds = candidates[i]->getFastFuzzyExtents();
			if (!(extents.min().x > bounds.max().x) && !(extents.min().y > bounds.max().y) &&
			    !(extents.min().z > bounds.max().z) && !(extents.max().y < bounds.min().y) &&
			    !(extents.max().x < bounds.min().x) && !(extents.max().z < bounds.min().z))
				found.append(candidates[i]);
		}
	}
}

template void G3D::Array<RBX::Contact*>::resize(int, bool);
template void G3D::Array<RBX::Contact*>::append(RBX::Contact* const&);

namespace RBX
{
	void ContactManager::onPrimitiveExtentsChanged(Primitive* p)
	{
		spatialHash->onPrimitiveExtentsChanged(p);
	}

	bool ContactManager::intersectingOthers(
	    Primitive* check, const std::set<Primitive*>& checkSet, float overlapIgnored)
	{
		for (Contact* cur = check->getFirstContact(); cur != NULL; cur = check->getNextContact(cur))
		{
			if (checkSet.find(cur->otherPrimitive(check)) == checkSet.end() && cur->computeIsColliding(overlapIgnored))
				return true;
		}
		return false;
	}

	Primitive* ContactManager::getHit(const G3D::Ray& worldRay, const G3D::Array<const Primitive*>* ignorePrim,
	    const HitTestFilter* filter, G3D::Vector3& hitPoint, bool& inside) const
	{
		world->update();

		Primitive* fastHit;
		{
			bool stopped;
			fastHit = getFastHit(worldRay, ignorePrim, filter, hitPoint, inside, stopped);

			if (stopped)
				fastHit = NULL;

			if (!fastHit)
			{
				hitPoint = G3D::Vector3::zero();
				inside = false;
			}
		}
		return fastHit;
	}

#ifdef CONTACTMANAGER_HEADER_DECLARES_ONRELEASEPAIR
	void ContactManager::onReleasePair(Primitive* p0, Primitive* p1)
	{
		if (Contact* contact = Primitive::getContact(p0, p1))
			world->destroyContact(contact);
	}
#endif

	void ContactManager::onNewPair(Primitive* p0, Primitive* p1)
	{
		Contact* contact = createContact(p0, p1);
		world->insertContact(contact);
	}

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

	Primitive* ContactManager::getHit(const G3D::Ray& worldRay, const std::vector<const Primitive*>* ignorePrim,
	    const HitTestFilter* filter, G3D::Vector3& hitPoint, bool& inside) const
	{
		G3D::Array<const Primitive*> tempIgnore;
		tempIgnore = *ignorePrim;
		return getHit(worldRay, &tempIgnore, filter, hitPoint, inside);
	}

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

	bool ContactManager::intersectingOthers(Primitive* check, float overlapIgnored)
	{
		std::set<Primitive*> checkSet;
		checkSet.insert(check);
		return intersectingOthers(check, checkSet, overlapIgnored);
	}
}

template class G3D::Array<RBX::Contact*>;
template class G3D::Array<RBX::Primitive const*>;
template class std::_Tree<
    std::_Tset_traits<RBX::Primitive*, std::less<RBX::Primitive*>, std::allocator<RBX::Primitive*>, 0> >;
template class std::allocator<RBX::Primitive*>;
template class std::allocator<std::_Tree_nod<
    std::_Tset_traits<RBX::Primitive*, std::less<RBX::Primitive*>, std::allocator<RBX::Primitive*>, 0> >::_Node*>;

namespace RBX
{
	Primitive* ContactManager::getHitLegacy(const G3D::Ray& originDirection, const Primitive* ignorePrim,
	    const HitTestFilter* filter, G3D::Vector3& hitPointWorld, float& distanceToHit,
	    const float& maxSearchDepth) const
	{
		G3D::Ray searchRay =
		    G3D::Ray::fromOriginAndDirection(originDirection.origin, originDirection.direction * maxSearchDepth);

		G3D::Array<const Primitive*> ignore;
		if (ignorePrim)
			ignore.append(ignorePrim);

		Primitive* hit = getHit(searchRay, &ignore, filter, hitPointWorld, ignoreBool);
		distanceToHit = hit ? (hitPointWorld - searchRay.origin).length() : 0.0f;
		return hit;
	}
}

// ---- merged from ContactManagerLifetime.cpp, ContactManagerGetFastHit.cpp, ContactManagerHit.cpp ----
namespace RBX
{
	ContactManager::ContactManager(World* value) : spatialHash(new SpatialHash(value, this)), world(value) {}

	ContactManager::~ContactManager()
	{
		delete spatialHash;
	}

	void ContactManager::onPrimitiveAdded(Primitive* p)
	{
		spatialHash->onPrimitiveAdded(p);
	}

	void ContactManager::onPrimitiveRemoved(Primitive* p)
	{
		spatialHash->onPrimitiveRemoved(p);
	}

	void ContactManager::stepWorld(const G3D::Array<Primitive*>& primitives)
	{
		spatialHash->onPrimitivesExtentsChanged(primitives);
	}

	Primitive* ContactManager::getFastHit(const G3D::Ray& ray, const G3D::Array<const Primitive*>* ignore,
	    const HitTestFilter* filter, G3D::Vector3& hitPoint, bool& hitSurface, bool& blocked) const
	{
		G3D::Array<Primitive*> found;

		Vector3int32 grid = SpatialHash::realToHashGrid(0, ray.origin);

		float length = ray.direction.magnitude();
		float maxDistance = (std::min)(5000.0f, length);

		G3D::Ray unitRay = ray.unit();

		do
		{
			found.resize(0, false);
			spatialHash->getPrimitivesAtAllLevels(grid, found);

			Primitive* hit = getSlowHit(found, unitRay, ignore, filter, hitPoint, maxDistance, hitSurface, blocked);

			if (hit != 0)
			{
				G3D::Vector3 gridCenter((float)grid.x, (float)grid.y, (float)grid.z);
				Extents extents = SpatialHash::hashGridToRealExtents(0, gridCenter);

				if (extents.min().x - 0.001f <= hitPoint.x && extents.min().y - 0.001f <= hitPoint.y && extents.min().z - 0.001f <= hitPoint.z && hitPoint.x <= extents.max().x + 0.001f && hitPoint.y <= extents.max().y + 0.001f && hitPoint.z <= 0.001f + extents.max().z)
				{
					return hit;
				}
			}
		} while (spatialHash->getNextGrid(grid, unitRay, maxDistance));

		return 0;
	}

	static inline const Primitive* const* findIgnored(const G3D::Array<const Primitive*>& a, const Primitive* p)
	{
		for (int i = 0; i < a.size(); ++i)
		{
			if (a[i] == p)
				return &a[0] + i;
		}
		return &a[0] + a.size();
	}

	Primitive* ContactManager::getSlowHit(const G3D::Array<Primitive*>& primitives, const G3D::Ray& unitRay,
	    const G3D::Array<const Primitive*>* ignorePrim, const HitTestFilter* filter, G3D::Vector3& hitPoint, float maxDistance,
	    bool& inside, bool& stopped) const
	{
		float bestOffset = maxDistance;
		float stopOffset = maxDistance;
		Primitive* bestPrimitive = 0;

		stopped = false;
		inside = false;

		for (int i = 0; i < primitives.size(); ++i)
		{
			Primitive* primitive = primitives[i];

			bool notIgnored;
			if (ignorePrim != 0)
				notIgnored = findIgnored(*ignorePrim, primitive) == &(*ignorePrim)[0] + ignorePrim->size();
			else
				notIgnored = true;

			HitTestFilter::Result result;
			if (filter != 0)
				result = filter->filterResult(primitive);
			else
				result = HitTestFilter::INCLUDE_PRIM;

			if (notIgnored && result != HitTestFilter::IGNORE_PRIM)
			{
				G3D::Vector3 worldPos = primitive->getCoordinateFrame().translation;
				float radius = primitive->getRadius();

				float along = (worldPos - unitRay.origin).dot(unitRay.direction);

				if ((worldPos - (unitRay.origin + unitRay.direction * along)).magnitude() <= radius)
				{
					G3D::Vector3 thisHitPoint(0.0f, 0.0f, 0.0f);
					bool thisInside;

					if (primitive->hitTest(unitRay, thisHitPoint, thisInside))
					{
						float distance = (thisHitPoint - unitRay.origin).dot(unitRay.direction);

						if (distance > 0.0f)
						{
							switch (result)
							{
							case HitTestFilter::STOP_TEST:
								if (distance < stopOffset)
								{
									stopped = true;
									stopOffset = distance;
								}
								break;

							case HitTestFilter::INCLUDE_PRIM:
								if (distance < bestOffset)
								{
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

		if (stopped && bestPrimitive != 0 && bestOffset < stopOffset)
		{
			stopped = false;
		}

		return bestPrimitive;
	}
}
