// ContactManager.cpp
// Creates contacts between primitives and answers ray and overlap queries.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/ContactManager.h"
#include "v8world/Contact.h"
#include "v8world/Primitive.h"
#include "v8world/World.h"
#include "v8world/SpatialHash.h"

#include "v8kernel/Body.h"
#include "v8world/Joint.h"
#include "v8world/SleepStage.h"
#include "v8world/IMoving.h"
#include "util/StlExtra.h"
namespace RBX
{
	// Creates the contact type matching the two geometry shapes.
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

	// Finds primitives whose bounds overlap a box.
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

	void ContactManager::onPrimitiveExtentsChanged(Primitive* p)
	{
		spatialHash->onPrimitiveExtentsChanged(p);
	}

	// Returns true if the primitive collides with anything outside the given set.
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

	// Casts a ray and returns the first primitive hit.
	Primitive* ContactManager::getHit(const G3D::Ray& worldRay, const G3D::Array<const Primitive*>* ignorePrim,
	    const HitTestFilter* filter, G3D::Vector3& hitPoint, bool& inside) const
	{
		world->update();

		Primitive* fastHit;
		bool stopped;
		fastHit = getFastHit(worldRay, ignorePrim, filter, hitPoint, inside, stopped);

		if (stopped)
			fastHit = NULL;

		if (!fastHit)
		{
			hitPoint = G3D::Vector3::zero();
			inside = false;
		}
		return fastHit;
	}

	void ContactManager::onReleasePair(Primitive* p0, Primitive* p1)
	{
		if (Contact* contact = Primitive::getContact(p0, p1))
			world->destroyContact(contact);
	}

	void ContactManager::onNewPair(Primitive* p0, Primitive* p1)
	{
		Contact* contact = createContact(p0, p1);
		world->insertContact(contact);
	}

	// Rebuilds a primitive's contacts after its shape type changes.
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

	// Ray cast taking the ignore list as a std::vector.
	Primitive* ContactManager::getHit(const G3D::Ray& worldRay, const std::vector<const Primitive*>* ignorePrim,
	    const HitTestFilter* filter, G3D::Vector3& hitPoint, bool& inside) const
	{
		G3D::Array<const Primitive*> tempIgnore;
		tempIgnore = *ignorePrim;
		return getHit(worldRay, &tempIgnore, filter, hitPoint, inside);
	}

	// Returns true if any of the primitives collides with something outside the group.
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

	// Same test for a single primitive.
	bool ContactManager::intersectingOthers(Primitive* check, float overlapIgnored)
	{
		std::set<Primitive*> checkSet;
		checkSet.insert(check);
		return intersectingOthers(check, checkSet, overlapIgnored);
	}

	// Ray cast with one ignored primitive and a maximum distance, also returning hit distance.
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

	// Walks the spatial hash grid along the ray looking for a hit.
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

				if (extents.min().x - 0.001f <= hitPoint.x && extents.min().y - 0.001f <= hitPoint.y &&
				    extents.min().z - 0.001f <= hitPoint.z && hitPoint.x <= extents.max().x + 0.001f &&
				    hitPoint.y <= extents.max().y + 0.001f && hitPoint.z <= 0.001f + extents.max().z)
				{
					return hit;
				}
			}
		} while (spatialHash->getNextGrid(grid, unitRay, maxDistance));

		return 0;
	}

	// Finds a primitive in the ignore array.
	static inline const Primitive* const* findIgnored(const G3D::Array<const Primitive*>& a, const Primitive* p)
	{
		for (int i = 0; i < a.size(); ++i)
		{
			if (a[i] == p)
				return &a[0] + i;
		}
		return &a[0] + a.size();
	}

	// Tests candidate primitives precisely and keeps the nearest hit.
	Primitive* ContactManager::getSlowHit(const G3D::Array<Primitive*>& primitives, const G3D::Ray& unitRay,
	    const G3D::Array<const Primitive*>* ignorePrim, const HitTestFilter* filter, G3D::Vector3& hitPoint,
	    float maxDistance, bool& inside, bool& stopped) const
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

	void ContactManager::doStats()
	{
		spatialHash->doStats();
	}

	void ContactManager::onPrimitivesExtentsChanged(const G3D::Array<Primitive*>& primitives)
	{
		spatialHash->onPrimitivesExtentsChanged(primitives);
	}

	SleepInfo::SleepInfo() : state(Sim::WAKE_PENDING), sleepCount(0) {}

	SleepInfo::~SleepInfo() {}

	SimJob* Clump::getSimJob()
	{
		return simJob;
	}

	// A clump may sleep only if every part in the assembly can collide.
	bool Clump::computeCanSleep() const
	{
		for (PrimIterator it = PrimIterator::begin(rootPrimitive, PrimIterator::IN_ASSEMBLY); *it != NULL; ++it)
		{
			if (!(*it)->getCanCollide())
			{
				return false;
			}
		}
		return true;
	}

	Body* Clump::getBody()
	{
		return rootPrimitive->getBody();
	}

	// Tells every part owner in the assembly that it moved.
	void Clump::notifyMoved()
	{
		for (PrimIterator it = PrimIterator::begin(rootPrimitive, PrimIterator::IN_ASSEMBLY); *it != NULL; ++it)
		{
			(*it)->getOwner()->notifyMoved();
		}
	}

	void Clump::putInKernel(Kernel* kernel)
	{
		IPipelined::putInKernel(kernel);
	}

	void Clump::removeFromKernel()
	{
		IPipelined::removeFromKernel();
	}

	void Clump::setSleepInfo(SleepInfo* value)
	{
		sleepInfo = value;
	}

	Assembly* Clump::getRootAssembly()
	{
		return parent != NULL ? parent->getRootAssembly() : static_cast<Assembly*>(this);
	}

	// Invalidates cached size and sleep data up the parent chain.
	void Clump::onPrimitivesChanged()
	{
		externalEdgesDirty = true;
		maxRadius.setDirty();
		canSleep.setDirty();

		if (parent != NULL)
		{
			parent->onPrimitivesChanged();
		}
	}

	// Assigns the assembly to this clump and all its children.
	void Clump::setAssembly(Assembly* value)
	{
		assembly = value;

		for (unsigned int i = 0; i < children.size(); i++)
		{
			children[i]->setAssembly(value);
		}
	}

	void Clump::onPrimitiveCanSleepChanged(Primitive* p)
	{
		canSleep.setDirty();
	}

	// 005e6790 (INFERRED name): removes a part and its clump children, then invalidates cached data.
	void Clump::removePrimitive(Primitive* p)
	{
		removePrimitiveImp(p);
		onPrimitivesChanged();
	}

	// Adds a rigidly jointed primitive to the parent's clump and fixes its body offset.
	// INFERRED name: addRigidChild (AssemblyLayout.h).
	void Clump::addRigidChild(Primitive* parent, Joint* j, Primitive* child)
	{
		Clump* clump = parent->getClump();

		child->setClump(clump);
		child->getBody()->setParent(parent->getBody());

		clump->onPrimitivesChanged();

		child->getBody()->setMeInParent(static_cast<RigidJoint*>(j)->getChildInParent(parent, child));
	}

	// Attaches a child clump and body to its parent through a motor.
	void Assembly::addMotorChild(Primitive* parent, MotorJoint* m, Primitive* child)
	{
		child->getClump()->setParent(parent->getClump());
		child->getBody()->setParent(parent->getBody());
		child->getBody()->setMeInParent(m->resetLink());
	}

	// Moves this clump under a new parent, updating both child lists.
	void Clump::setParent(Clump* newParent)
	{
		if (newParent != parent)
		{
			if (parent != NULL)
			{
				fastRemoveShort(parent->children, static_cast<Assembly*>(this));
				parent->onPrimitivesChanged();
			}

			parent = newParent;

			if (parent != NULL)
			{
				parent->addChild(static_cast<Assembly*>(this));
			}

			setAssembly(getRootAssembly());
			onPrimitivesChanged();
		}
	}

	// Detaches its root part, children and parent.
	Clump::~Clump()
	{
		removePrimitive(rootPrimitive);

		while (children.size() != 0)
		{
			children.back()->setParent(NULL);
		}

		setParent(NULL);
	}

	// Creates a clump around a root part.
	Clump::Clump(Primitive* root)
	    : externalEdgesDirty(true),
	      sleepInfo(NULL),
	      rootPrimitive(root),
	      parent(NULL),
	      simJob(NULL),
	      sleepStepId(-1),
	      sleepStepCount(-1),
	      maxRadius(this, &Clump::computeMaxRadius),
	      canSleep(this, &Clump::computeCanSleep)
	{
		assembly = static_cast<Assembly*>(this);
		Primitive* p = rootPrimitive;
		p->setClump(this);
		p->getBody()->setParent(NULL);
		onPrimitivesChanged();
	}

	// Recursively removes a primitive and its clump children from the clump.
	// INFERRED name.
	void Clump::removePrimitiveImp(Primitive* p)
	{
		Primitive* child;
		while ((child = PrimIterator::findFirstChild(p, PrimIterator::IN_CLUMP)) != NULL)
		{
			removePrimitiveImp(child);
			// INFERRED: 005e6011 calls onPrimitivesChanged 005e62a0 here, inlined everywhere else.
#pragma inline_depth(0)
			onPrimitivesChanged();
#pragma inline_depth()
		}
		p->getBody()->setParent(NULL);
		p->setClump(NULL);
	}

	// Orders assemblies by their root part's GUID.
	bool lessAssembly(const Assembly* a0, const Assembly* a1)
	{
		if (a0 == a1)
		{
			return false;
		}

		if (a0->getRootPrimitive() == a1->getRootPrimitive())
		{
			return false;
		}

		return Guid::compare(&a0->getRootPrimitive()->getGuid(), &a1->getRootPrimitive()->getGuid()) == -1;
	}

	void Clump::updateRigidChild(Primitive* parent, Joint* j, Primitive* child)
	{
		child->getBody()->setMeInParent(static_cast<RigidJoint*>(j)->getChildInParent(parent, child));
	}

	// Finds the active joint connecting a part toward its parent.
	Joint* Clump::getJointToParent(Primitive* p)
	{
		Joint* joint = p->getFirstJoint();

		while (joint != NULL)
		{
			if (joint->getActive())
			{
				Primitive* other = joint->getPrimitive(0);

				if (p == other)
				{
					other = joint->getPrimitive(1);
				}

				if (other == NULL || p->getBody()->getParent() == other->getBody())
				{
					return joint;
				}
			}

			joint = p->getNextJoint(joint);
		}

		return NULL;
	}

	bool Clump::getAnchored() const
	{
		return rootPrimitive->getAnchor();
	}

	// Counts motor joints in this clump and its children.
	unsigned int Clump::numMotors() const
	{
		unsigned int answer = 0;
		Joint* joint = getJointToParent(rootPrimitive);

		if (static_cast<Edge*>(joint)->getEdgeType() == Edge::JOINT && joint->getJointType() == Joint::MOTOR_JOINT)
		{
			answer = 1;
		}

		for (unsigned int i = 0; i < children.size(); i++)
		{
			answer += children[i]->numMotors();
		}

		return answer;
	}

	// Finds the motor joint with the given index by walking the clump tree.
	const MotorJoint* Clump::getMotorImp(unsigned int& motorId) const
	{
		Joint* joint = getJointToParent(rootPrimitive);

		if (static_cast<Edge*>(joint)->getEdgeType() == Edge::JOINT && joint->getJointType() == Joint::MOTOR_JOINT)
		{
			if (motorId == 0)
			{
				return static_cast<MotorJoint*>(joint);
			}

			motorId--;
		}

		for (unsigned int i = 0; i < children.size(); i++)
		{
			const MotorJoint* motor = children[i]->getMotorImp(motorId);

			if (motor != NULL)
			{
				return motor;
			}
		}

		return NULL;
	}

	MotorJoint* Assembly::getMotor(unsigned int index)
	{
		unsigned int i = index;

		return const_cast<MotorJoint*>(getMotorImp(i));
	}

	// Computes the radius around the centre of mass that encloses all parts.
	float Clump::computeMaxRadius() const
	{
		float answer = 0;
		G3D::Vector3 offsetCenter = rootPrimitive->getBody()->getBranchCofmPos();

		for (PrimIterator it = PrimIterator::begin(rootPrimitive, PrimIterator::IN_ASSEMBLY); *it != NULL; ++it)
		{
			Primitive* primitive = *it;

			G3D::Vector3 offset = primitive->getBody()->getCoordinateFrame().translation - offsetCenter;
			G3D::Vector3 extent = Math::vector3Abs(offset);

			answer = std::max(answer, (extent + primitive->getGeometry()->getGridSize() * 0.5f).magnitude());
		}

		return answer;
	}

	// Collects all edges leaving the clump.
	// INFERRED name.
	void Clump::computeExternalEdges(G3D::Array<Edge*>& edges)
	{
		EdgeIterator it = EdgeIterator::begin(rootPrimitive);
		EdgeIterator stop = EdgeIterator::end();

		for (; it != stop; ++it)
		{
			edges.append(*it);
		}
	}

	// Returns the clump's external edges, rebuilding the cache if dirty.
	// INFERRED name.
	const G3D::Array<Edge*>& Clump::getExternalEdges()
	{
		if (externalEdgesDirty)
		{
			externalEdges.fastClear();
			computeExternalEdges(externalEdges);
		}

		externalEdgesDirty = false;
		return externalEdges;
	}

	void Clump::addChild(Assembly* child)
	{
		children.push_back(child);
		std::sort(children.begin(), children.end(), lessAssembly);
	}

	PrimIterator Assembly::assemblyPrimBegin(void) const
	{
		return PrimIterator::begin(getRootPrimitive(), PrimIterator::IN_ASSEMBLY);
	}

	PrimIterator Assembly::assemblyPrimEnd(void) const
	{
		return PrimIterator::end(PrimIterator::IN_ASSEMBLY);
	}

	// Returns the assembly on the other side of an edge.
	Assembly* Assembly::otherAssembly(Edge* e) const
	{
		Assembly* assembly0 = e->getPrimitive(0)->getAssemblyNoCheck();
		Assembly* assembly1 = e->getPrimitive(1)->getAssemblyNoCheck();

		return assembly0 != this ? assembly0 : assembly1;
	}
}

#include "v8world/Tolerance.h"
#include "v8kernel/Kernel.h"
#include "v8kernel/Connector.h"

#include "util/Units.h"
#include "v8datamodel/Hopper.h"
namespace RBX
{
	RotateJoint::RotateJoint(
	    Primitive* axlePrim, Primitive* holePrim, const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1)
	    : MultiJoint(axlePrim, holePrim, c0, c1, 2), rotateConnector(NULL)
	{
	}

	RotateJoint::RotateJoint() : MultiJoint(2), rotateConnector(NULL) {}

	RotateJoint::~RotateJoint() {}

	void RotateJoint::removeFromKernel()
	{
		rotateConnector = NULL;
		MultiJoint::removeFromKernel();
	}

	// Passes the channel value to the connector as its goal.
	void RotatePJoint::stepWorld()
	{
		RotateConnector* connector = rotateConnector;
		if (connector)
			connector->getKernelInput()->setGoalCalc(channelValue);
	}

	// Converts the channel value to a per-kernel-step angle delta.
	void RotateVJoint::stepWorld()
	{
		RotateConnector* connector = rotateConnector;
		if (connector)
		{
			float perWorldStep = channelValue / (float)Constants::worldStepsPerUiStep();
			connector->getKernelInput()->setDelta(perWorldStep / (float)Constants::kernelStepsPerWorldStep());
		}
	}

	// Reads the input value and wakes both parts when it is nonzero.
	void DynamicRotateJoint::stepUi(int uiStepId)
	{
		channelValue = getChannelValue(uiStepId);
		if (channelValue != 0.0f)
		{
			World* world = getWorld();
			world->ticklePrimitive(getPrimitive(0), true);
			world->ticklePrimitive(getPrimitive(1), true);
		}
	}

	RotatePJoint::RotatePJoint(
	    Primitive* axlePrim, Primitive* holePrim, const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1)
	    : DynamicRotateJoint(axlePrim, holePrim, c0, c1)
	{
	}

	RotateVJoint::RotateVJoint(
	    Primitive* axlePrim, Primitive* holePrim, const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1)
	    : DynamicRotateJoint(axlePrim, holePrim, c0, c1)
	{
	}

	// Creates the joint class that matches the surface type.
	RotateJoint* RotateJoint::surfaceTypeToJoint(SurfaceType surfaceType, Primitive* axlePrim, Primitive* holePrim,
	    const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1)
	{
		switch (surfaceType)
		{
			case ROTATE:
				return new RotateJoint(axlePrim, holePrim, c0, c1);
			case ROTATE_P:
				return new RotatePJoint(axlePrim, holePrim, c0, c1);
			case ROTATE_V:
				return new RotateVJoint(axlePrim, holePrim, c0, c1);
			default:
				return NULL;
		}
	}

	// Computes the joint's drive value from the axle surface's controller input and parameters.
	float RotateJoint::getChannelValue(int uiStepId)
	{
		NormalId axleId = getAxleId(); // Matrix3ToNormalId is called before the axle primitive is loaded
		const SurfaceData& axleSurface = getAxlePrim()->getSurfaceData(axleId);

		Controller* controller = getAxlePrim()->getController();

		float value = controller->getValue(axleSurface.inputType);
		float paramA = axleSurface.paramA;
		float paramB = axleSurface.paramB;

		float dt = Constants::uiDt() * uiStepId;

		switch (axleSurface.inputType)
		{
			case Controller::NO_INPUT:
				return 0.0;
			case Controller::CONSTANT_INPUT:
				return paramB;
			case Controller::SIN_INPUT:
				return sin(dt * paramB) * paramA;
			case Controller::LEFT_TRACK_INPUT:
				if (value < -0.1)
					return value * fabs(paramA);
				else if (value > 0.1)
					return value * fabs(paramB);
				return 0.0;
			case Controller::RIGHT_TRACK_INPUT:
				if (value < -0.1)
					return -(value * fabs(paramA));
				else if (value > 0.1)
					return -(value * fabs(paramB));
				return 0.0;
			default:
				if (value < -0.1)
					return -(value * paramA);
				else if (value > 0.1)
					return value * paramB;
				return 0.0;
		}
	}

	// Creates a rotate joint if two faces have rotate surfaces and line up.
	RotateJoint* RotateJoint::canBuildJoint(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		SurfaceType s0 = p0->getSurfaceType(nId0);
		SurfaceType s1 = p1->getSurfaceType(nId1);
		if (!(s0 >= ROTATE || s1 >= ROTATE))
			return NULL;

		const G3D::CoordinateFrame& c0 = p0->getCoordinateFrame();
		const G3D::CoordinateFrame& c1 = p1->getCoordinateFrame();

		G3D::Vector3 n0 = Math::getWorldNormal(nId0, c0);
		G3D::Vector3 n1 = Math::getWorldNormal(nId1, c1);

		if (Math::angle(n0, -n1) > 0.025f)
			return NULL;

		Face f0 = p0->getFaceInWorld(nId0);
		Face f1 = p1->getFaceInWorld(nId1);

		if (Face::hasOverlap(f0, f1, 0.35f) && Face::overlapWithinPlanes(f0, f1, 0.05f))
		{
			G3D::Vector3 center0 = f0.center();
			G3D::Vector3 center1 = f1.center();

			bool inExtrusion0 = f1.fuzzyContainsInExtrusion(center0, 0.05f);
			bool inExtrusion1 = f0.fuzzyContainsInExtrusion(center1, 0.05f);
			bool isAxle0 = s0 >= ROTATE && inExtrusion0;
			bool isAxle1 = s1 >= ROTATE && inExtrusion1;

			if (!isAxle0 && !isAxle1)
				return NULL;

			if (!isAxle0 || (isAxle1 && p1->getGeometry()->getGridSize().sum() > p0->getGeometry()->getGridSize().sum()))
			{
				std::swap(nId0, nId1);
				std::swap(s0, s1);
				std::swap(p0, p1);
				std::swap(center0, center1);
				std::swap(n0, n1);
			}

			G3D::CoordinateFrame axleInP0 = p0->getFaceCoordInObject(nId0);
			G3D::Vector3 axlePtWorld = p0->getCoordinateFrame().pointToWorldSpace(axleInP0.translation);
			G3D::Vector3 axlePtInP1 = p1->getCoordinateFrame().pointToObjectSpace(axlePtWorld);

			NormalId oppNId1 = normalIdOpposite(nId1);
			G3D::CoordinateFrame holeInP1(normalIdToMatrix3(oppNId1), Math::toGrid(axlePtInP1, 0.1f));
			G3D::Vector3 holePtWorld = p1->getCoordinateFrame().pointToWorldSpace(holeInP1.translation);
			if (!Tolerance::pointsUnaligned(axlePtWorld, holePtWorld))
			{
				for (int i = 0; i < 2; i++)
				{
					float multiplier = i == 0 ? 1.0f : -1.0f;

					G3D::Vector3 ref0 = axlePtWorld - n0 * multiplier;
					G3D::Vector3 ref1 = holePtWorld + n1 * multiplier;
					if (Tolerance::pointsUnaligned(ref0, ref1))
						return NULL;
				}

				return surfaceTypeToJoint(s0, p0, p1, axleInP0, holeInP1);
			}
		}

		return NULL;
	}

	// Estimates the torque arm from the smaller of the two parts' cross sections.
	float RotateJoint::getTorqueArmLength()
	{
		G3D::Vector3 ownerSize = getAxlePrim()->getGeometry()->getGridSize();
		G3D::Vector3 otherSize = getHolePrim()->getGeometry()->getGridSize();

		NormalId axleId = getAxleId();
		NormalId holeId = normalIdOpposite(Matrix3ToNormalId(getJointCoord(1).rotation));

		int holeIndex0 = (holeId + 1) % 3;
		int holeIndex1 = (holeId + 2) % 3;

		float ownerMax = std::max(ownerSize[(axleId + 1) % 3], ownerSize[(axleId + 2) % 3]);
		float otherMax = std::max(otherSize[holeIndex0], otherSize[holeIndex1]);

		return std::min(ownerMax, otherMax) * 0.1f;
	}

	// Creates the connectors holding axle and hole together in the physics kernel.
	void RotateJoint::putInKernel(Kernel* _kernel)
	{
		MultiJoint::putInKernel(_kernel);

		Body* b0 = getAxlePrim()->getBody();
		Body* b1 = getHolePrim()->getBody();

		G3D::CoordinateFrame cAxleWorld = b0->getCoordinateFrame() * jointCoord0;
		G3D::CoordinateFrame cHoleWorld = b1->getCoordinateFrame() * jointCoord1;

		G3D::Vector3 vAxleWorld = cAxleWorld.rotation.getColumn(2);
		G3D::Vector3 vHoleWorld = cHoleWorld.rotation.getColumn(2);

		for (int i = 0; i < 2; i++)
		{
			float multiplier = i == 0 ? -1.0f : 1.0f;

			G3D::Vector3 pAxleWorldPos = vAxleWorld * multiplier + cAxleWorld.translation;
			G3D::Vector3 pHoleWorldPos = vHoleWorld * multiplier + cHoleWorld.translation;

			Point* pAxleWorld = getKernel()->newPoint(b0, pAxleWorldPos);
			Point* pHoleWorld = getKernel()->newPoint(b1, pHoleWorldPos);

			PointToPointBreakConnector* connector =
			    new PointToPointBreakConnector(pAxleWorld, pHoleWorld, getJointK(), Math::inf());
			addToMultiJoint(pAxleWorld, pHoleWorld, connector);
		}

		if (getJointType() == ROTATE_P_JOINT || getJointType() == ROTATE_V_JOINT)
		{
			G3D::Vector3 center0 = cAxleWorld.translation;
			G3D::Vector3 perp = cAxleWorld.rotation.getColumn(0);
			G3D::Vector3 marker0 = perp * 10.0f + center0;

			Point* pMarker0 = getKernel()->newPoint(b0, marker0);
			Point* pMarker1 = getKernel()->newPoint(b1, marker0);

			RotateConnector* connector =
			    new RotateConnector(getPoint(0), getPoint(2), pMarker0, pMarker1, getJointK(), getTorqueArmLength());
			rotateConnector = connector;
			addToMultiJoint(pMarker0, pMarker1, connector);
		}
	}

	// True if both joint frames coincide in position and axis.
	bool MotorJoint::isAligned()
	{
		G3D::CoordinateFrame baseWorld = getPrimitive(0)->getCoordinateFrame() * jointCoord0;
		G3D::CoordinateFrame otherBaseWorld = getPrimitive(1)->getCoordinateFrame() * jointCoord1;

		if (Math::fuzzyEq(baseWorld.translation, otherBaseWorld.translation, 0.00001f))
		{
			if (Math::fuzzyEq(baseWorld.rotation.getColumn(2), otherBaseWorld.rotation.getColumn(2), 0.00001f))
				return true;
		}
		return false;
	}

	// Rebuilds the revolute link in the right parent-child order at the current angle.
	RevoluteLink* MotorJoint::resetLink()
	{
		int reversed = getPrimitive(1)->getBody()->getParent() != getPrimitive(0)->getBody();
		link->reset(reversed == 0 ? jointCoord0 : jointCoord1, reversed == 1 ? jointCoord0 : jointCoord1);
		link->setJointAngle(currentAngle);
		return link;
	}

	MotorJoint::MotorJoint() : link(new RevoluteLink()), currentAngle(0.0f), maxVelocity(0.0f), desiredAngle(0.0f) {}

	MotorJoint::~MotorJoint()
	{
		delete link;
	}

	// Sets the motor angle and updates the live link.
	void MotorJoint::setCurrentAngle(float value)
	{
		if (currentAngle != value)
		{
			currentAngle = value;
			if (getWorld())
				link->setJointAngle(value);
		}
	}

	// Turns toward the desired angle by at most the max velocity each step.
	void MotorJoint::stepUi(int uiStepId)
	{
		float velocity = fabs(maxVelocity);
		float delta = desiredAngle - currentAngle;
		if (fabs(delta) < velocity)
			setCurrentAngle(desiredAngle);
		else if (delta > 0.0f)
			setCurrentAngle(currentAngle + velocity);
		else
			setCurrentAngle(currentAngle - velocity);
	}

	GlueJoint::GlueJoint(
	    Primitive* p0, Primitive* p1, const G3D::CoordinateFrame& jointCoord0, const G3D::CoordinateFrame& jointCoord1)
	    : MultiJoint(p0, p1, jointCoord0, jointCoord1, 4),
	      overlapInP0(),
	      overlapInP1()
	{
		NormalId nId0 = Matrix3ToNormalId(this->jointCoord0.rotation);
		Face face0inP0 = p0->getFaceInObject(nId0);

		NormalId nId1 = normalIdOpposite(Matrix3ToNormalId(this->jointCoord1.rotation));
		Face face1inP1 = p1->getFaceInObject(nId1);

		Face face0inJoint0 = face0inP0.toObjectSpace(jointCoord0);
		Face face1inJoint1 = face1inP1.toObjectSpace(jointCoord1);

		Face overlapInJoint0 = face0inJoint0.projectOverlapOnMe(face1inJoint1);
		overlapInJoint0.snapToGrid(0.1f);

		this->overlapInP0 = overlapInJoint0.toWorldSpace(jointCoord0);
		this->overlapInP1 = overlapInJoint0.toWorldSpace(jointCoord1);
	}

	bool GlueJoint::compatibleSurfaces(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		SurfaceType s0 = p0->getSurfaceType(nId0);
		SurfaceType s1 = p1->getSurfaceType(nId1);
		return s0 == GLUE || s1 == GLUE;
	}

	// Creates a glue joint from the overlapping area of two faces if their surfaces allow it.
	GlueJoint* GlueJoint::canBuildJoint(Primitive* p0, Primitive* p1, NormalId nId0, NormalId nId1)
	{
		if (!compatibleSurfaces(p0, p1, nId0, nId1) || !canBuildJointLoose(p0, p1, nId0, nId1))
			return NULL;

		Face f0 = p0->getFaceInWorld(nId0);
		Face f1 = p1->getFaceInWorld(nId1);

		Face overlapOn0 = f0.projectOverlapOnMe(f1);
		Face overlapOn1 = f1.projectOverlapOnMe(f0);

		Face offsetInP0 = overlapOn0.toObjectSpace(p0->getCoordinateFrame());
		Face offsetInP1 = overlapOn1.toObjectSpace(p1->getCoordinateFrame());

		offsetInP0.snapToGrid(0.1f);
		offsetInP1.snapToGrid(0.1f);

		Face offset0World = offsetInP0.toWorldSpace(p0->getCoordinateFrame());
		Face offset1World = offsetInP1.toWorldSpace(p1->getCoordinateFrame());

		if (!Face::cornersAligned(offset0World, offset1World, 0.05f))
			return NULL;

		G3D::CoordinateFrame jointCoord0 = p0->getFaceCoordInObject(nId0);
		G3D::CoordinateFrame jointCoord0InWorld = p0->getCoordinateFrame() * jointCoord0;
		G3D::CoordinateFrame jc0InP1 = p1->getCoordinateFrame().toObjectSpace(jointCoord0InWorld);
		G3D::CoordinateFrame jointCoord1 = Math::snapToGrid(jc0InP1, 0.1f);

		return new GlueJoint(p0, p1, jointCoord0, jointCoord1);
	}

	GlueJoint::GlueJoint() : MultiJoint(4), overlapInP0(), overlapInP1() {}

	float GlueJoint::getMaxForce()
	{
		G3D::Vector2 size = overlapInP0.size();
		return Units::kmsForceToRbx(Constants::getKmsMaxJointForce(size.x, size.y));
	}

	// Transforms a local point into world space.
	// INFERRED: the first point is pointToWorldSpace written out (calling it for both reverses the x87 operand order).
	G3D::Vector3 gluePointWorld(const G3D::CoordinateFrame& f, const G3D::Vector3& v)
	{
		return G3D::Vector3(
		    f.rotation[0][0] * v[0] + f.rotation[0][1] * v[1] + f.rotation[0][2] * v[2] + f.translation[0],
		    f.rotation[1][0] * v[0] + f.rotation[1][1] * v[1] + f.rotation[1][2] * v[2] + f.translation[1],
		    f.rotation[2][0] * v[0] + f.rotation[2][1] * v[1] + f.rotation[2][2] * v[2] + f.translation[2]);
	}

	// Creates the kernel points and connectors at the four corners of the glued overlap.
	void GlueJoint::putInKernel(Kernel* _kernel)
	{
		MultiJoint::putInKernel(_kernel);

		Body* b0 = getPrimitive(0)->getBody();
		Body* b1 = getPrimitive(1)->getBody();

		NormalId nId0 = Matrix3ToNormalId(jointCoord0.rotation);

		for (int i = 0; i < 4; ++i)
		{
			G3D::Vector3 p0World = gluePointWorld(b0->getPV().position, overlapInP0[i]);
			G3D::Vector3 p1World = b1->getPV().position.pointToWorldSpace(overlapInP1[i]);

			Point* p0 = getKernel()->newPoint(b0, p0World);
			Point* p1 = getKernel()->newPoint(b1, p1World);

			NormalBreakConnector* connector = new NormalBreakConnector(p0, p1, getJointK(), getMaxForce(), nId0);
			addToMultiJoint(p0, p1, connector);
		}
	}
}
