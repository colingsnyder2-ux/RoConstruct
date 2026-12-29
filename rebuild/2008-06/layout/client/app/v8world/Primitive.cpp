// Primitive.cpp
// Physics primitive: size, shape, anchoring, surfaces, material values and edge lists.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/Joint.h"
#include "v8world/Contact.h"
#include "v8world/AssemblyLayout.h"
#include "v8world/IMoving.h"
#include "v8world/World.h"
#include "v8world/Primitive.h"
#include "v8kernel/Constants.h"
#include "v8world/Ball.h"
#include "v8world/Block.h"
#include "v8world/SleepStage.h"

namespace RBX
{
	Joint* Primitive::getNextJoint(Joint* prev) const
	{
		int i = prev->getIndex(this) + 1;
		return i < joints.edges.size() ? static_cast<Joint*>(joints.edges[i]) : NULL;
	}

	Contact* Primitive::getNextContact(Contact* prev)
	{
		int i = prev->getIndex(this) + 1;
		return i < contacts.edges.size() ? static_cast<Contact*>(contacts.edges[i]) : NULL;
	}

	// Sets dragging and tells the world if the anchored state changed.
	void Primitive::setDragging(bool _dragging)
	{
		bool oldAnchored = dragging || anchored || jointAnchored;
		if (dragging != _dragging)
		{
			dragging = _dragging;
			bool newAnchored = dragging || anchored || jointAnchored;
			if (newAnchored != oldAnchored && world)
			{
				if (newAnchored)
					world->onPrimitiveAddedAnchor(this);
				else
					world->onPrimitiveRemovingAnchor(this);
			}
		}
	}

	// Sets anchored and tells the world if the anchored state changed.
	void Primitive::setAnchor(bool _anchored)
	{
		bool oldAnchored = dragging || anchored || jointAnchored;
		if (anchored != _anchored)
		{
			anchored = _anchored;
			bool newAnchored = dragging || anchored || jointAnchored;
			if (newAnchored != oldAnchored && world)
			{
				if (newAnchored)
					world->onPrimitiveAddedAnchor(this);
				else
					world->onPrimitiveRemovingAnchor(this);
			}
		}
	}

	// Sets joint anchoring and tells the world if the anchored state changed.
	void Primitive::setJointAnchored(bool _jointAnchored)
	{
		bool oldAnchored = dragging || anchored || jointAnchored;
		if (jointAnchored != _jointAnchored)
		{
			jointAnchored = _jointAnchored;
			bool newAnchored = dragging || anchored || jointAnchored;
			if (newAnchored != oldAnchored && world)
			{
				if (newAnchored)
					world->onPrimitiveAddedAnchor(this);
				else
					world->onPrimitiveRemovingAnchor(this);
			}
		}
	}

	// Limits size to 512 per side and a maximum volume.
	G3D::Vector3 Primitive::clipToSafeSize(const G3D::Vector3& newSize)
	{
		G3D::Vector3 answer = newSize.min(G3D::Vector3(512.0f, 512.0f, 512.0f));
		const float maxVolume = 1000000.0f;
		if (answer.x * answer.y * answer.z > maxVolume)
			answer.y = floor(maxVolume / (answer.x * answer.z));
		return answer;
	}

	// Sets body mass and matching inertia.
	void Primitive::setMassInertia(float mass)
	{
		body->setMass(mass);
		body->setMoment(geometry->getMoment(mass));
		JointK.setDirty();
	}

	// Resizes the geometry within safe limits and updates mass and the world.
	void Primitive::setGridSize(const G3D::Vector3& gridSize)
	{
		G3D::Vector3 safe = clipToSafeSize(gridSize);
		if (safe != geometry->getGridSize())
		{
			fuzzyExtentsStateId = -2;
			geometry->setGridSize(safe);
			setMassInertia(geometry->getGridVolume());
			if (world)
				world->onPrimitiveExtentsChanged(this);
			JointK.setDirty();
		}
	}

	void Primitive::setPV(const PV& pv)
	{
		body->setVelocity(pv.velocity);
		setCoordinateFrame(pv.position);
	}

	Assembly* Primitive::getAssembly() const
	{
		return clump ? clump->getAssembly() : NULL;
	}

	// getAssembly without the NULL check
	Assembly* Primitive::getAssemblyNoCheck() const
	{
		return clump->getAssembly();
	}

	// Swaps the geometry shape while keeping the size.
	void Primitive::setPrimitiveType(Geometry::GeometryType geometryType)
	{
		if (geometry->getGeometryType() != geometryType)
		{
			G3D::Vector3 oldSize = geometry->getGridSize();
			if (geometry)
				delete geometry;

			geometry = newGeometry(geometryType);

			if (world)
				world->onPrimitiveGeometryTypeChanged(this);

			setGridSize(oldSize);
			JointK.setDirty();
		}
	}

	// Moves the primitive; in an assembly only the root primitive can be moved.
	void Primitive::setCoordinateFrame(const G3D::CoordinateFrame& value)
	{
		if (value != body->getCoordinateFrame())
		{
			Assembly* assembly = getAssembly();
			if (!assembly)
			{
				body->setCoordinateFrame(value);
				myOwner->notifyMoved();
				if (world)
					world->onPrimitiveExtentsChanged(this);
			}
			else
			{
				if (assembly->getRootClump()->getRootPrimitive() == this)
				{
					body->setCoordinateFrame(value);
					assembly->notifyMoved();
					world->onAssemblyExtentsChanged(assembly);
					if (!(dragging || anchored || jointAnchored))
						world->ticklePrimitive(this, false);
				}
			}
		}
	}

	// Returns the first rigid joint in the list from a given edge.
	RigidJoint* Primitive::getFirstRigidAt(Edge* start)
	{
		while (start != NULL)
		{
			if (RigidJoint::isRigidJoint(start))
				return static_cast<RigidJoint*>(start);

			Joint* next = getNextJoint(static_cast<Joint*>(start));
			start = next;
		}

		return NULL;
	}

	RigidJoint* Primitive::getNextRigid(RigidJoint* prev)
	{
		return getFirstRigidAt(getNextJoint(prev));
	}

	Face Primitive::getFaceInWorld(NormalId objectFace)
	{
		return getFaceInObject(objectFace).toWorldSpace(body->getPV().position);
	}

	// Returns the frame at the minimum corner of the part.
	G3D::CoordinateFrame Primitive::getGridCorner() const
	{
		const G3D::CoordinateFrame& pos = body->getPV().position;
		G3D::Vector3 hVec = -(geometry->getGridSize() * 0.5f);

		return G3D::CoordinateFrame(pos.rotation, pos.pointToWorldSpace(hVec));
	}

	void Primitive::setGridCorner(const G3D::CoordinateFrame& gridCorner)
	{
		G3D::Vector3 hVec = geometry->getGridSize() * 0.5f;
		setCoordinateFrame(G3D::CoordinateFrame(gridCorner.rotation, gridCorner.pointToWorldSpace(hVec)));
	}

	// Removes a joint or contact from both primitives.
	void Primitive::removeEdge(Edge* e)
	{
		Primitive* p0 = e->getPrimitive(0);
		Primitive* p1 = e->getPrimitive(1);

		if (e->getEdgeType() == Edge::JOINT)
		{
			p0->joints.removeEdge(e);
			if (p1)
				p1->joints.removeEdge(e);
		}
		else
		{
			p0->contacts.removeEdge(e);
			p1->contacts.removeEdge(e);
		}
	}

	// Adds a joint or contact to both primitives.
	void Primitive::insertEdge(Edge* e)
	{
		Primitive* p0 = e->getPrimitive(0);
		Primitive* p1 = e->getPrimitive(1);

		if (e->getEdgeType() == Edge::JOINT)
		{
			p0->joints.insertEdge(e);
			if (p1)
				p1->joints.insertEdge(e);
		}
		else
		{
			p0->contacts.insertEdge(e);
			p1->contacts.insertEdge(e);
		}
	}

	// Appends an edge and remembers its index.
	void EdgeList::insertEdge(Edge* e)
	{
		e->setIndex(owner, edges.size());
		edges.append(e);
		otherPrimitives.append(e->otherPrimitive(owner));
	}

	// Removes an edge by swapping the last one into its place.
	void EdgeList::removeEdge(Edge* e)
	{
		int index = e->getIndex(owner);
		Edge* lastEdge = edges.last();
		Primitive* lastPrimitive = otherPrimitives.last();
		edges[index] = lastEdge;
		otherPrimitives[index] = lastPrimitive;
		edges.popDiscard();
		otherPrimitives.popDiscard();
		lastEdge->setIndex(owner, index);
		e->setIndex(owner, -1);
	}

	void Primitive::setSurfaceType(NormalId index, SurfaceType value)
	{
		if (surfaceType[index] != value)
			surfaceType[index] = value;
	}

	// Iterates joints first, then contacts.
	Edge* Primitive::getNextEdge(Edge* prev) const
	{
		if (prev->getEdgeType() == Edge::JOINT)
		{
			int i = prev->getIndex(this) + 1;
			Edge* next = i < joints.edges.size() ? joints.edges[i] : NULL;
			if (next)
				return next;
			return contacts.edges.size() > 0 ? contacts.edges[0] : NULL;
		}
		else
		{
			int i = prev->getIndex(this) + 1;
			return i < contacts.edges.size() ? contacts.edges[i] : NULL;
		}
	}

	const Guid& Primitive::getGuid() const
	{
		return guid;
	}

	// 005e7ae0 (INFERRED name, see Primitive2008.h): joints.edges[i] (data at +0x38), cast to Joint.
	Joint* Primitive::getJoint(int i) const
	{
		return rbx_static_cast<Joint*>(joints.edges[i]);
	}

	// contacts.edges (+0x18 + 0x4: data +0x1c, size +0x20), first element or NULL.
	Contact* Primitive::getFirstContact()
	{
		return contacts.edges.size() > 0 ? static_cast<Contact*>(contacts.edges[0]) : NULL;
	}

	float Primitive::computeJointK() const
	{
		Geometry::GeometryType type = geometry->getGeometryType();
		return Constants::getJointK(geometry->getGridSize(), type == Geometry::GEOMETRY_BALL);
	}

	// Creates ball, block or empty geometry for a type.
	Geometry* Primitive::newGeometry(Geometry::GeometryType geometryType)
	{
		switch (geometryType)
		{
		case Geometry::GEOMETRY_BALL:
			return new Ball();
		case Geometry::GEOMETRY_BLOCK:
			return new Block();
		default:
			return Geometry::nullGeometry();
		}
	}

	// INFERRED: file-local views of the sleep state; newTouch is exact only when the status is read through members.
	struct SleepInfoView
	{
		int state;
	};
	struct AssemblyView
	{
		char unknown0[0x18];
		SleepInfoView* sleepInfo;
		int getSleepStatus() const { return sleepInfo ? sleepInfo->state : 0; }
	};
	struct ClumpView
	{
		char unknown0[0x24];
		AssemblyView* assembly;
		int getSleepStatus() const { return assembly->getSleepStatus(); }
	};

	// INFERRED: file-local helper. Awake test of the assembly via the clump (+0x24) and SleepInfo (+0x18): AWAKE, RECURSIVE_WAKE_PENDING, WAKE_PENDING in that order (005e74e3, same as 0064bc60).
	static inline bool clumpIsMoving(Clump* clump)
	{
		int state = reinterpret_cast<ClumpView*>(clump)->getSleepStatus();
		return state == Sim::AWAKE || state == Sim::RECURSIVE_WAKE_PENDING || state == Sim::WAKE_PENDING;
	}

	void newTouch(Primitive* touch, Primitive* touchOther)
	{
		Clump* clumpTouch = touch->getClump();
		Clump* clumpOTouch = touchOther->getClump();

		if (touch->getOwner()->reportTouches() && (clumpIsMoving(clumpTouch) || clumpIsMoving(clumpOTouch)))
		{
			touch->getWorld()->onPrimitiveTouched(touch, touchOther);
		}
	}

	// Changes the +0x14 value only while the primitive is outside a world.
	void Primitive::setSizeMultiplier(int value)
	{
		if (value != sizeMultiplier && world == NULL)
			sizeMultiplier = value;
	}

	// 005e7470 (INFERRED name, Primitive2008.h; callers 00669b83 / 00669b9a): depth of the body (+0xa0) in its body tree, parent +0x14 inline, rest via Body getDepth 005e7370.
	int Primitive::getBodyDepth() const
	{
		Body* b = body;
		return b->getParent() ? b->getParent()->getDepth() + 1 : 1;
	}

	// Returns the first weld or snap joint.
	RigidJoint* Primitive::getFirstRigid()
	{
		return getFirstRigidAt(joints.edges.size() > 0 ? joints.edges[0] : NULL);
	}

	// Finds the contact between two primitives, searching the shorter list.
	Contact* Primitive::getContact(Primitive* p0, Primitive* p1)
	{
		Primitive* least = p0->contacts.edges.size() < p1->contacts.edges.size() ? p0 : p1;
		Primitive* other = least == p0 ? p1 : p0;
		for (int i = 0; i < least->contacts.edges.size(); ++i)
		{
			if (least->contacts.otherPrimitives[i] == other)
				return static_cast<Contact*>(least->contacts.edges[i]);
		}
		return NULL;
	}

	// Returns the primitive on the child side of a joint.
	Primitive* Primitive::downstreamPrimitive(Joint* joint)
	{
		Primitive* result = joint->getPrimitive(0);
		Primitive* other = joint->getPrimitive(1);
		if (other && result->getBody()->getParent() != other->getBody())
			result = other;
		return result;
	}

	EdgeList::~EdgeList() {}
	float Primitive::getRadius() const { return geometry->getRadius(); }

	bool Primitive::disableSleep = false;

	// Creates a primitive of the given geometry type with smooth surfaces and no world.
	Primitive::Primitive(Geometry::GeometryType geometryType)
	    : guidSetExternally(false),
	      sizeMultiplier(1),
	      contacts(this),
	      joints(this),
	      worldIndex(-1),
	      traverseId(-1),
	      world(NULL),
	      clump(NULL),
	      clumpDepth(-1),
	      spatialNodes(NULL),
	      fuzzyExtentsStateId(-2),
	      geometry(newGeometry(geometryType)),
	      body(new Body),
	      myOwner(NULL),
	      dragging(false),
	      anchored(false),
	      jointAnchored(false),
	      canSleep(false),
	      canCollide(true),
	      friction(0.0f),
	      elasticity(0.75f),
	      controller(NullController::getStaticNullController()),
	      JointK(this, &Primitive::computeJointK)
	{
		for (int i = 0; i < 6; i++)
		{
			surfaceType[i] = NO_SURFACE;
			surfaceData[i] = NULL;
		}
	}

	// Frees geometry, body and surface data.
	Primitive::~Primitive()
	{
		Geometry::GeometryType type = geometry->getGeometryType();
		if (type != Geometry::GEOMETRY_NONE)
		{
			delete geometry;
			delete body;
		}
		for (int i = 0; i < 6; i++)
			delete surfaceData[i];
	}

	Joint* Primitive::getFirstJoint() const
	{
		return joints.edges.size() > 0 ? rbx_static_cast<Joint*>(joints.edges[0]) : NULL;
	}

	Edge* Primitive::getFirstEdge() const
	{
		return joints.edges.size() > 0 ? joints.edges[0] : (contacts.edges.size() > 0 ? contacts.edges[0] : NULL);
	}

	const G3D::CoordinateFrame& Primitive::getCoordinateFrame() const
	{
		return body->getPV().position;
	}

	// 0.01f 0082748c. Not exact: only the x87 operand order of the three c + r adds differs (target x: r + c, y/z: c + r).
	Extents Primitive::computeFuzzyExtents() const
	{
		Extents extents = Extents::fromCenterCorner(body->getCoordinateFrame().translation, geometry->getCenterToCorner(body->getCoordinateFrame().rotation));
		extents.expand(0.01f);

		return extents;
	}

	// Returns cached loose bounds, recomputed when the body has moved.
	const Extents& Primitive::getFastFuzzyExtents() const
	{
		if (fuzzyExtentsStateId != body->getStateIndex())
		{
			fuzzyExtents = computeFuzzyExtents();
			fuzzyExtentsStateId = body->getStateIndex();
		}

		return fuzzyExtents;
	}

	bool Primitive::hitTest(const G3D::Ray& worldRay, G3D::Vector3& worldHitPoint, bool& inside)
	{
		G3D::Ray localRay = body->getCoordinateFrame().toObjectSpace(worldRay);
		G3D::Vector3 localHitPoint;

		if (geometry->hitTest(localRay, localHitPoint, inside))
		{
			worldHitPoint = body->getCoordinateFrame().pointToWorldSpace(localHitPoint);
			return true;
		}

		return false;
	}

	void Primitive::onNewTouch(Primitive* p0, Primitive* p1)
	{
		newTouch(p0, p1);
		newTouch(p1, p0);
	}

	// Sets the surface controller, using a null controller for none.
	void Primitive::setController(Controller* _controller)
	{
		if (!_controller)
			_controller = NullController::getStaticNullController();

		if (controller != _controller)
			controller = _controller;
	}

	// INFERRED: 2008-layout Primitive setters.

	// Sets friction and updates contacts.
	void Primitive::setFriction(float _friction)
	{
		if (_friction != friction)
		{
			friction = _friction;
			if (world)
				world->onPrimitiveContactParametersChanged(this);
		}
	}

	// Sets elasticity and updates contacts.
	void Primitive::setElasticity(float _elasticity)
	{
		if (_elasticity != elasticity)
		{
			elasticity = _elasticity;
			if (world)
				world->onPrimitiveContactParametersChanged(this);
		}
	}

	void Primitive::setGuid(const Guid& g)
	{
		guid.copyDataFrom(g);
		guidSetExternally = true;
	}

	Contact* Primitive::getContact(int i)
	{
		return static_cast<Contact*>(contacts.edges[i]);
	}

	// Stores per-face surface data, keeping memory only for non-empty faces.
	void Primitive::setSurfaceData(NormalId id, const SurfaceData& newSurfaceData)
	{
		if (!surfaceData[id] && newSurfaceData.isEmpty())
			return;

		if (surfaceData[id] && *surfaceData[id] == newSurfaceData)
			return;

		if (newSurfaceData.isEmpty())
		{
			delete surfaceData[id];
			surfaceData[id] = NULL;
			return;
		}
		else if (!surfaceData[id])
		{
			surfaceData[id] = new SurfaceData;
		}

		*surfaceData[id] = newSurfaceData;
	}

	void Primitive::setClump(Clump* set)
	{
		if (set != clump)
			clump = set;
	}

	void Primitive::setCanCollide(bool value)
	{
		if (value != canCollide)
		{
			canCollide = value;
			if (world)
				world->onPrimitiveCanCollideChanged(this);
		}
	}

	void Primitive::setCanSleep(bool _canSleep)
	{
		if (_canSleep != canSleep)
			canSleep = _canSleep;
	}

	G3D::CoordinateFrame Primitive::getFaceCoordInObject(NormalId objectFace)
	{
		return G3D::CoordinateFrame(
		    normalIdToMatrix3(objectFace), normalIdToVector3(objectFace) * geometry->getGridSize());
	}

	// Face::fromExtentsSide of the local extents (+-gridSize / 2).
	Face Primitive::getFaceInObject(NormalId objectFace)
	{
		return Face::fromExtentsSide(getExtentsLocal(), objectFace);
	}

	void Primitive::setVelocity(const Velocity& vel)
	{
		body->setVelocity(vel);
	}

	// Returns the joint between two primitives, or null, by scanning the shorter joint list.
	Joint* Primitive::getJoint(Primitive* p0, Primitive* p1)
	{
		Primitive* smaller = p0->joints.edges.size() < p1->joints.edges.size() ? p0 : p1;
		Primitive* other = smaller == p0 ? p1 : p0;
		for (int i = 0; i < smaller->joints.edges.size(); ++i)
		{
			if (smaller->joints.otherPrimitives[i] == other)
				return static_cast<Joint*>(smaller->joints.edges[i]);
		}
		return NULL;
	}
}

#include "v8world/Controller.h"

namespace RBX
{
	// Returns the colour that marks a controller type.
	G3D::Color3 Controller::controllerTypeToColor(ControllerType controllerType)
	{
		switch (controllerType)
		{
		case PLAYER_CONTROLLER:
			return G3D::Color3::purple();
		case PRIMARY_CONTROLLER:
			return G3D::Color3::blue();
		case SECONDARY_CONTROLLER:
			return G3D::Color3::red();
		case AI_CHASE_CONTROLLER:
			return G3D::Color3::black();
		case AI_FLEE_CONTROLLER:
			return G3D::Color3::yellow();
		default:
			return G3D::Color3::gray();
		}
	}
}
