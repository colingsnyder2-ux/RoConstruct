// Primitive.cpp
// Physics primitives, simulation kernel, accoutrements, and Freefall humanoid states.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/Joint.h"
#include "v8world/World.h"
#include "v8world/Ball.h"
#include "v8world/Block.h"
#include "v8world/SleepStage.h"

#include <G3D/AABox.h>
#include <G3D/CollisionDetection.h>
#include "v8kernel/Connector.h"
#include "util/Profiling.h"
#include "v8kernel/Kernel.h"
#include "v8datamodel/BrickColor.h"
#include <boost/thread/recursive_mutex.hpp>
#include "util/Units.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/JointInstance.h"
#include "humanoid/Humanoid.h"
#include "tool/DragUtilities.h"
#include "Network/Players.h"
#include "ActiveDocView.h"
#include "v8tree/ServiceFind.h"
#include "v8datamodel/PartInstance.h"
#include "humanoid/HumanoidStates.h"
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

	// 005e7ae0 (INFERRED name, see Primitive.h): joints.edges[i] (data at +0x38), cast to Joint.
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

	// 005e7470 (INFERRED name, Primitive.h; callers 00669b83 / 00669b9a): depth of the body (+0xa0) in its body tree, parent +0x14 inline, rest via Body getDepth 005e7370.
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

// Block methods, RBX::BlockTemplate and the std::map of templates.

	static G3D::Vector3 vector3Abs(const G3D::Vector3& value)
	{
		return G3D::Vector3(fabsf(value.x), fabsf(value.y), fabsf(value.z));
	}

	struct myLess : public std::binary_function<G3D::Vector3, G3D::Vector3, bool>
	{
		// Orders vectors by x, then y, then z, so they can be used as map keys.
		bool operator()(const G3D::Vector3& a, const G3D::Vector3& b) const
		{
			if (a.x < b.x)
				return true;
			if (a.x > b.x)
				return false;
			if (a.y < b.y)
				return true;
			if (a.y > b.y)
				return false;
			if (a.z < b.z)
				return true;
			return false;
		}
	};

	class BlockTemplate
	{
	public:
		static const G3D::Vector3* getVertices(const G3D::Vector3& corner);

	private:
		BlockTemplate(const G3D::Vector3& _corner);

		class BlockTemplates : public std::map<G3D::Vector3, BlockTemplate*, myLess>
		{
		public:
			~BlockTemplates();
		};

		static BlockTemplates blockTemplates;

		G3D::Vector3 vertices[8]; // +0x0 .. +0x60
	};

	BlockTemplate::BlockTemplates BlockTemplate::blockTemplates;

	G3D::Matrix3 Block::getMoment(float mass) const
	{
		return getMomentHollow(mass);
	}

	// thin-shell moment per axis (main axis x, then the two others cyclically).
	G3D::Matrix3 Block::getMomentHollow(float mass) const
	{
		G3D::Vector3 size = gridSize;

		float area = 2 * (size.x * size.y + size.y * size.z + size.z * size.x);
		G3D::Vector3 I;
		for (int i = 0; i < 3; i++)
		{
			int j = (i + 1) % 3;
			int k = (i + 2) % 3;
			float x = size[i];
			float y = size[j];
			float z = size[k];

			float Ix = (mass / (2.0f * area)) *
			    ((y * y * y * z / 3.0f) + (y * z * z * z / 3.0f) + (x * y * z * z) + (x * y * y * y / 3.0f) +
			        (x * y * y * z) + (x * z * z * z / 3.0f));
			I[i] = Ix;
		}
		return Math::fromDiagonal(I);
	}

	float Block::getGridVolume() const
	{
		return gridSize.z * gridSize.y * gridSize.x;
	}

	// Returns the vertex and normal id for the box edge picked by the clip signs.
	const G3D::Vector3* Block::getEdgePoint(const G3D::Vector3int16& clip, NormalId& normalID) const
	{
		if (clip.x == 0)
		{
			normalID = NORM_X;
			return &vertices[4 + 2 * (clip.y <= 0) + (clip.z <= 0)];
		}
		if (clip.y == 0)
		{
			normalID = NORM_Y;
			return &vertices[2 + 4 * (clip.x <= 0) + (clip.z <= 0)];
		}
		normalID = NORM_Z;
		return &vertices[2 * (2 * (clip.x <= 0) + (clip.y <= 0)) + 1];
	}

	// Returns a vertex and normal id for the box face picked by the clip signs.
	const G3D::Vector3* Block::getPlanePoint(const G3D::Vector3int16& clip, NormalId& normalID) const
	{
		if (clip.x != 0)
		{
			normalID = clip.x > 0 ? NORM_X : NORM_X_NEG;
			return &vertices[4 * (clip.x <= 0)];
		}
		if (clip.y != 0)
		{
			normalID = clip.y > 0 ? NORM_Y : NORM_Y_NEG;
			return &vertices[2 * (clip.y <= 0)];
		}
		normalID = clip.z > 0 ? NORM_Z : NORM_Z_NEG;
		return &vertices[clip.z <= 0];
	}

	// Chooses plane, edge or point contact data for a ball outside the block.
	GeoPairType Block::getBallBlockInfo(
	    int onBorder, G3D::Vector3int16 clip, const G3D::Vector3*& offset, NormalId& normalID)
	{
		if (onBorder == 1)
		{
			offset = getPlanePoint(clip, normalID);
			return BALL_PLANE_PAIR;
		}
		if (onBorder == 2)
		{
			offset = getEdgePoint(clip, normalID);
			return BALL_EDGE_PAIR;
		}
		offset = getCornerPoint(clip);
		return BALL_POINT_PAIR;
	}

	// Finds the nearest face for a ball whose centre is inside the block.
	GeoPairType Block::getBallInsideInfo(const G3D::Vector3& ray, const G3D::Vector3*& offset, NormalId& normalID)
	{
		float smallest = 1e30f;
		const G3D::Vector3& corner = *vertices;

		for (int i = 0; i < 3; i++)
		{
			float d = corner[i] - ray[i];
			if (smallest > d)
			{
				smallest = d;
				normalID = (NormalId)i;
			}
			d = ray[i] - corner[i];
			if (smallest > d)
			{
				smallest = d;
				normalID = (NormalId)(i + 3);
			}
		}

		offset = normalID > 2 ? &vertices[7] : vertices;
		return BALL_PLANE_PAIR;
	}

	// Clamps a local point to the box and records which axes were clipped.
	void Block::projectToFace(G3D::Vector3& ray, G3D::Vector3int16& clip, int& onBorder)
	{
		onBorder = 0;
		const G3D::Vector3& corner = *vertices;

		if (ray.x > corner.x)
		{
			ray.x = corner.x;
			onBorder++;
			clip.x = 1;
		}
		if (ray.x < -corner.x)
		{
			ray.x = -corner.x;
			onBorder++;
			clip.x = -1;
		}
		if (ray.y > corner.y)
		{
			ray.y = corner.y;
			onBorder++;
			clip.y = 1;
		}
		if (ray.y < -corner.y)
		{
			ray.y = -corner.y;
			onBorder++;
			clip.y = -1;
		}
		if (ray.z > corner.z)
		{
			ray.z = corner.z;
			onBorder++;
			clip.z = 1;
		}
		if (ray.z < -corner.z)
		{
			ray.z = -corner.z;
			onBorder++;
			clip.z = -1;
		}
	}

	// Projects a vertex to 2D coordinates on the given face.
	G3D::Vector2 Block::getProjectedVertex(const G3D::Vector3& vertex, NormalId normalID)
	{
		G3D::Vector2 answer(0, 0);
		switch (normalID)
		{
			case NORM_X:
				answer.x = vertex.y;
				answer.y = vertex.z;
				break;
			case NORM_Y:
				answer.x = vertex.z;
				answer.y = vertex.x;
				break;
			case NORM_Z:
				answer.x = vertex.x;
				answer.y = vertex.y;
				break;
			case NORM_X_NEG:
				answer.x = vertex.z;
				answer.y = vertex.y;
				break;
			case NORM_Y_NEG:
				answer.x = vertex.x;
				answer.y = vertex.z;
				break;
			case NORM_Z_NEG:
				answer.x = vertex.y;
				answer.y = vertex.x;
				break;
		}
		return answer;
	}

	// Returns the index of the face edge selected by the direction of the rotated axis.
	int Block::getClosestEdge(const G3D::Matrix3& rotation, NormalId normalID, G3D::Vector3& crossAxis)
	{
		G3D::Vector3 axisInBody;
		for (int r = 0; r < 3; ++r)
		{
			float sum = crossAxis[2] * rotation[2][r];
			sum += crossAxis[1] * rotation[1][r];
			sum += crossAxis[0] * rotation[0][r];
			axisInBody[r] = sum;
		}
		G3D::Vector2 projected = getProjectedVertex(axisInBody, normalID);

		if (projected.y > 0)
		{
			if (projected.x > 0)
				return normalID * 4;
			return normalID * 4 + 1;
		}
		if (projected.x > 0)
			return normalID * 4 + 3;
		return normalID * 4 + 2;
	}

	// Generates the eight corner vertices of a box from its half size.
	BlockTemplate::BlockTemplate(const G3D::Vector3& _corner)
	{
		float x = -fabsf(_corner.x);
		float y = -fabsf(_corner.y);
		float z = -fabsf(_corner.z);

		for (int i = 0; i < 2; i++)
		{
			x *= -1.0f;
			for (int j = 0; j < 2; j++)
			{
				y *= -1.0f;
				for (int k = 0; k < 2; k++)
				{
					z *= -1.0f;
					vertices[4 * i + 2 * j + k] = G3D::Vector3(x, y, z);
				}
			}
		}
	}

	// Ray tests the box, handling rays that start inside it.
	bool Block::hitTest(const G3D::Ray& rayInMe, G3D::Vector3& localHitPoint, bool& inside)
	{
		G3D::Vector3 halfSize = gridSize * 0.5f;
		inside = false;

		bool hit = G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(
		    rayInMe.origin, rayInMe.direction, G3D::AABox(-halfSize, halfSize), localHitPoint, inside);

		if (!inside)
			return hit;

		inside = false;
		G3D::Ray outsideRay =
		    G3D::Ray::fromOriginAndDirection(rayInMe.origin - rayInMe.direction * 1000.0f, rayInMe.direction);
		G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(
		    outsideRay.origin, outsideRay.direction, G3D::AABox(-halfSize, halfSize), localHitPoint, inside);
		return true;
	}

	// Returns the largest extent of the rotated corners, used as a world-space half size.
	G3D::Vector3 Block::getCenterToCorner(const G3D::Matrix3& rotation) const
	{
		if (cornerRadius < 3.0f)
			return G3D::Vector3(cornerRadius, cornerRadius, cornerRadius);

		G3D::Vector3 maxValue = vector3Abs(rotation * vertices[0]);
		for (int i = 1; i < 4; i++)
			maxValue = maxValue.max(vector3Abs(rotation * vertices[i]));
		return maxValue;
	}

	// Returns the cached vertices for a box size, creating them on first use.
	const G3D::Vector3* BlockTemplate::getVertices(const G3D::Vector3& corner)
	{
		BlockTemplates::iterator iter = blockTemplates.find(corner);
		if (iter != blockTemplates.end())
			return iter->second->vertices;

		BlockTemplate* answer = new BlockTemplate(corner);
		blockTemplates[corner] = answer;
		return answer->vertices;
	}

	void Block::onSetSize()
	{
		vertices = BlockTemplate::getVertices(gridSize * -0.5f);
		cornerRadius = vertices[0].magnitude();
	}

	// Deletes every cached box vertex template.
	BlockTemplate::BlockTemplates::~BlockTemplates()
	{
		iterator iter = begin();
		while (iter != end())
		{
			delete iter->second;
			iter++;
		}
	}

	// Returns the vertex that starts the given edge or diagonal.
	const G3D::Vector3* Block::getEdgeVertex(int edgeId) const
	{
		if (edgeId < 12)
		{
			return &vertices[BLOCK_FACE_TO_VERTEX[edgeId / 4][edgeId % 4]];
		}
		else
		{
			int i = edgeId - 12;
			return &vertices[BLOCK_FACE_TO_VERTEX[i / 4][i + 1]];
		}
	}

	const int Block::BLOCK_FACE_TO_VERTEX[6][4] = {
	    {0, 2, 3, 1}, {0, 1, 5, 4}, {0, 4, 6, 2}, {4, 5, 7, 6}, {2, 6, 7, 3}, {1, 3, 7, 5}};

	const int Block::BLOCK_FACE_VERTEX_TO_EDGE[6][4] = {
	    {4, 11, 5, 8}, {8, 3, 9, 0}, {0, 7, 1, 4}, {9, 6, 10, 7}, {1, 10, 2, 11}, {5, 2, 6, 3}};

	class KernelData
	{
	public:
		KernelData();                                                       // 005fb5f0
		~KernelData();                                                      // 005fa970

		// IndexArray (single G3D::Array, same layout): bodyKineticEnergy 005faa50 reads the element by value
		// (IndexArray::operator[] returns tInstance*); Body::getKernelIndex is inline (removeBody 005fb110).
		IndexArray<Body, &Body::getKernelIndex> bodies;                     // +0x0
		IndexArray<Body, &Body::getLeafBodyIndex> leafBodies;               // +0xc
		// IndexArray: removePoint 005fb1a0 / newPoint 005fb260 index it through the out-of-line Point::
		// getKernelIndex 005fa610 and grow / shrink it with Array<Point*>::append 005fac30 / resize 005fa870.
		IndexArray<Point, &Point::getKernelIndex> points;                   // +0x18
		IndexArray<Connector, &Connector::getKernelIndex> connectors;       // +0x24
		IndexArray<Connector, &Connector::getKernelIndex> connectors2ndPass; // +0x30

		// 005faff0 (`ret 4`): for i in 0..1, Connector::getBody(i) (slot 4); a non-NULL body gets ++[body + 0x8] and,
		// when its root (+0x10) is in the kernel (root kernelIndex +0x0 != -1), it is not the root and its +0x4 index
		// is < 0, is appended to leafBodies with +0x4 = leafBodies.size() (analog name).
		void onConnectorAdded(Connector* c);                                // 005faff0
		// 005fb050 (`ret 4`): for i in 0..1, getBody(i); --[body + 0x8]; when it drops to 0 and +0x4 >= 0 the body is
		// swap-removed from leafBodies and +0x4 = -1 (analog name).
		void onConnectorRemoved(Connector* c);                              // 005fb050
		// 005faf90 (`ret 4`; caller Kernel::insertBody 005fb0e0): a body still in leafBodies (+0x4 >= 0) is swap-removed from
		// it, then bodies fastAppend (Array<Body*>::append 005fabc0) and addLeafBodies 005faed0 (analog name).
		void insertBody(Body* b);                                           // 005faf90
		// 005faed0 (`ret 4`, recursive): appends every descendant with numConnectors (+0x8) > 0 to leafBodies, setting its
		// +0x4 index (analog name).
		void addLeafBodies(Body* b);                                        // 005faed0
		// 005faf20 (`ret 4`, recursive; caller Kernel::removeBody 005fb110): updatePV 00599360 of the body, then every
		// descendant in leafBodies is swap-removed and its +0x4 index reset to -1 (analog name).
		void removeLeafBodies(Body* b);                                     // 005faf20
};

	// Sums the kinetic energy of all bodies.
	float Kernel::bodyKineticEnergy() const
	{
		float totalEnergy = 0.0;

		for (int i = 0; i < kernelData->bodies.size(); i++)
			totalEnergy += kernelData->bodies[i]->kineticEnergy();

		return totalEnergy;
	}

	// Sums the spring potential energy of all connectors.
	float Kernel::connectorSpringEnergy() const
	{
		float springPotential = 0.0f;

		for (int i = 0; i < kernelData->connectors.size(); ++i)
			springPotential += kernelData->connectors[i]->potentialEnergy();

		return springPotential;
	}

	// Math::orthonormalizeIfNecessary 005df0a0 of the rotation, Body::setCoordinateFrame 00614400. INFERRED name.
	void Kernel::moveBodiesTest(const G3D::Vector3& delta)
	{
		KernelData* data = kernelData;

		for (int i = 0; i < data->bodies.size(); i++)
		{
			Body* body = data->bodies[i];
			G3D::CoordinateFrame cframe = body->getCoordinateFrame();
			cframe.translation += delta;
			Math::rotateAboutYGlobal(cframe, 0.01f);
			Math::orthonormalizeIfNecessary(cframe.rotation);
			body->setCoordinateFrame(cframe);
		}
	}

	// Test mode that drives bodies back and forth in a fixed cycle.
	void Kernel::stepMoveBodiesTest(int worldStepId)
	{
		if (worldStepId % Constants::worldStepsPerUiStep() == 0)
		{
			int uiStepId = worldStepId / Constants::worldStepsPerUiStep();
			G3D::Vector3 direction(0.0f, 0.0f, 0.0f);

			switch ((uiStepId / Constants::uiStepsPerSec()) % 4)
			{
			case 0:
				direction.x = 1.0f;
				break;
			case 1:
				direction.y = 1.0f;
				break;
			case 2:
				direction.x = -1.0f;
				break;
			case 3:
				direction.y = -1.0f;
				break;
			}

			direction *= 0.4f;
			moveBodiesTest(direction);
		}
	}

	void Kernel::insertConnector(Connector* c)
	{
		kernelData->connectors.fastAppend(c);
		kernelData->onConnectorAdded(c);
	}

	// Removes a connector and resets the real time connector list.
	void Kernel::removeConnector(Connector* c)
	{
		kernelData->onConnectorRemoved(c);
		realTimeConnectors.resize(0, false);
		kernelData->connectors.fastRemove(c);
	}

	void Kernel::removePoint(Point* point)
	{
		kernelData->points.fastRemove(point);
	}

	// Returns a shared point at that position on the body, creating one if needed.
	Point* Kernel::newPoint(Body* _body, const G3D::Vector3& worldPos)
	{
		Point* nPoint = new Point(_body);

		nPoint->setWorldPos(worldPos);

		for (int i = 0; i < kernelData->points.size(); i++)
		{
			if (Point::sameBodyAndOffset(*nPoint, *kernelData->points[i]))
			{
				kernelData->points[i]->numOwners++;
				delete nPoint;
				return kernelData->points[i];
			}
		}
		kernelData->points.fastAppend(nPoint);
		return nPoint;
	}

	// Releases a point and deletes it when it has no owners.
	void Kernel::deletePoint(Point* point)
	{
		if (point)
		{
			point->numOwners--;
			if (point->numOwners == 0)
			{
				removePoint(point);
				delete point;
			}
		}
	}

	// (Array<Body*>::append 005fabc0); then the child's own children. INFERRED name.
	void KernelData::addLeafBodies(Body* b)
	{
		for (int i = 0; i < b->numChildren(); i++)
		{
			Body* child = b->getChild(i);
			if (child->numConnectors > 0)
			{
				leafBodies.fastAppend(child);
			}
			addLeafBodies(child);
		}
	}

	// Removes all descendant bodies from the kernel's leaf body list.
	// children. INFERRED name.
	void KernelData::removeLeafBodies(Body* b)
	{
		b->updatePV();

		for (int i = 0; i < b->numChildren(); i++)
		{
			Body* child = b->getChild(i);
			if (child->leafBodyIndex >= 0)
				leafBodies.fastRemove(child);
			removeLeafBodies(child);
		}
	}

	// Array<Body*>::append 005fabc0), then addLeafBodies 005faed0. INFERRED name.
	void KernelData::insertBody(Body* b)
	{
		if (b->leafBodyIndex >= 0)
			leafBodies.fastRemove(b);
		bodies.fastAppend(b);
		addLeafBodies(b);
	}

	// Adds a body and gives it the kernel time step.
	void Kernel::insertBody(Body* b)
	{
		kernelData->insertBody(b);

		float dt = Constants::kernelDt();
		if (b->simBody)
			b->simBody->dt = dt;
	}

	// Removes a body and its leaf descendants from the simulation.
	// result discarded (INFERRED: an unused local), bodies +0x0 fastRemove inline (kernelIndex +0x0, Array<Body*>::resize
	void Kernel::removeBody(Body* b)
	{
		float dt = Constants::kernelDt();
		KernelData* data = kernelData;
		data->bodies.fastRemove(b);
		data->removeLeafBodies(b);

		if (b->simBody)
			b->simBody->dt = 0.0f;
	}

	// Counts the connector on its bodies and tracks leaf bodies.
	void KernelData::onConnectorAdded(Connector* c)
	{
		for (int i = 0; i < 2; i++)
		{
			Body* b = c->getBody(i);
			if (b)
			{
				b->numConnectors++;
				Body* root = b->getRoot();
				if (root->getKernelIndex() != -1 && b != root && b->leafBodyIndex < 0)
				{
					leafBodies.fastAppend(b);
				}
			}
		}
	}

	// Uncounts the connector and drops leaf bodies with none left.
	void KernelData::onConnectorRemoved(Connector* c)
	{
		for (int i = 0; i < 2; i++)
		{
			Body* b = c->getBody(i);
			if (b)
			{
				b->numConnectors--;
				if (b->leafBodyIndex >= 0 && b->numConnectors == 0)
					leafBodies.fastRemove(b);
			}
		}
	}

	int Kernel::matrixSize() const
	{
		return kernelData->connectors.size() + 6 * kernelData->bodies.size();
	}

	void Kernel::insertConnector2ndPass(Connector* c)
	{
		kernelData->connectors2ndPass.fastAppend(c);
	}

	void Kernel::removeConnector2ndPass(Connector* c)
	{
		kernelData->connectors2ndPass.fastRemove(c);
	}

	// Advances the simulation by one world step.
	void Kernel::stepWorld(int worldStepId, int uiStepId, bool throttling, bool moveBodiesTest)
	{
		if (moveBodiesTest)
		{
			stepMoveBodiesTest(worldStepId);
			return;
		}

		KernelData* data = kernelData;
		inStepCode = true;
		Profiling::Mark mark(*profilingKernel.get(), false);

		if (throttling)
		{
			realTimeConnectors.resize(0, false);

			for (int i = 0; i < data->connectors.size(); i++)
			{
				if (!data->connectors[i]->canThrottle())
				{
					realTimeConnectors.append(data->connectors[i]);
				}
			}
		}

		float kernelDt = Constants::kernelDt();
		int kernelSteps = Constants::kernelStepsPerWorldStep();

		for (int i = 0; i < kernelSteps; i++)
		{
			for (int j = 0; j < data->points.size(); j++)
			{
				data->points[j]->step();
			}

			if (throttling)
			{
				for (int j = 0; j < realTimeConnectors.size(); j++)
				{
					realTimeConnectors[j]->computeForce(kernelDt, throttling);
				}
			}
			else
			{
				for (int j = 0; j < data->connectors.size(); j++)
				{
					data->connectors[j]->computeForce(kernelDt, throttling);
				}
			}

			for (int j = 0; j < data->points.size(); j++)
			{
				data->points[j]->forceToBody();
			}

			for (int j = 0; j < data->connectors2ndPass.size(); j++)
			{
				data->connectors2ndPass[j]->computeForce(kernelDt, throttling);
			}

			for (int j = 0; j < data->bodies.size(); j++)
			{
				data->bodies[j]->step(throttling);
			}

			for (int j = 0; j < data->leafBodies.size(); j++)
			{
				data->leafBodies[j]->getPV();
			}
		}
		inStepCode = false;
	}

	Kernel::Kernel(IStage* upstream)
	    : IStage(upstream, NULL),
	      inStepCode(false),
	      kernelData(new KernelData()),
	      profilingKernel(new Profiling::CodeProfiler("Kernel"))
	{
		++numKernels;
	}

	int Kernel::solverIterations() const
	{
		return (int)sqrt(sqrt((double)(6 * kernelData->bodies.size() + kernelData->connectors.size() + 4))) + 1;
	}

	int Kernel::numBodies() const
	{
		return kernelData->bodies.size();
	}

	int Kernel::numPoints() const
	{
		return kernelData->points.size();
	}

	int Kernel::numConnectors() const
	{
		return kernelData->connectors.size();
	}

	int Kernel::numLeafBodies() const
	{
		return kernelData->leafBodies.size();
	}

	float Kernel::totalKineticEnergy() const
	{
		return connectorSpringEnergy() + bodyKineticEnergy();
	}

	KernelData::KernelData() {}

	inline KernelData::~KernelData() {}

	int Kernel::numKernels;

	Kernel::~Kernel()
	{
		--numKernels;
		delete kernelData;
	}

	IStage::StageType Kernel::getStageType()
	{
		return KERNEL_STAGE;
	}

	void recoveredFrameMultiply(
	    const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out);
}

// INFERRED: cache member and function names.

namespace PlayerNativeMaterial
{
	namespace
	{
		struct Cache
		{
			std::map<RBX::BrickColor::Number, G3D::Color4> colors;
			std::map<RBX::BrickColor::Number, G3D::Color4> specular;
			boost::recursive_mutex mutex;
			Cache();
		};

		Cache::Cache() {}

		Cache* cache;
	}
}

inline void __cdecl initialize(void)
{
	PlayerNativeMaterial::cache = new PlayerNativeMaterial::Cache;
}

namespace RBX
{
	// Multiplies a matrix by the transpose of another.
	void mulMatrixMatrixTranspose(const G3D::Matrix3& _mat0, const G3D::Matrix3& _mat1, G3D::Matrix3& _answer)
	{
		const float* matrix0 = &_mat0[0][0];
		const float* matrix1 = &_mat1[0][0];
		float* answer = &_answer[0][0];

		for (int iRow = 0; iRow < 3; iRow++)
		{
			for (int iCol = 0; iCol < 3; iCol++)
			{
				answer[iRow * 3 + iCol] = matrix0[iRow * 3 + 0] * matrix1[iCol * 3 + 0] +
				                          matrix0[iRow * 3 + 1] * matrix1[iCol * 3 + 1] +
				                          matrix0[iRow * 3 + 2] * matrix1[iCol * 3 + 2];
			}
		}
	}

	// Computes angular velocity from angular momentum using the rotated inverse inertia.
	G3D::Vector3 computeRotVel(
	    const G3D::Matrix3& rot, const G3D::Vector3& momentRecip, const G3D::Vector3& angMomentum)
	{
		G3D::Matrix3 temp;
		G3D::Matrix3 iWorldInv;
		const float* matrix = &rot[0][0];
		float* answer = &temp[0][0];
		answer[0] = matrix[0] * momentRecip.x;
		answer[1] = matrix[1] * momentRecip.y;
		answer[2] = matrix[2] * momentRecip.z;
		answer[3] = matrix[3] * momentRecip.x;
		answer[4] = matrix[4] * momentRecip.y;
		answer[5] = matrix[5] * momentRecip.z;
		answer[6] = matrix[6] * momentRecip.x;
		answer[7] = matrix[7] * momentRecip.y;
		answer[8] = matrix[8] * momentRecip.z;
		mulMatrixMatrixTranspose(temp, rot, iWorldInv);
		return iWorldInv * angMomentum;
	}

	SimBody::SimBody(Body* _body)
	    : body(_body),
	      dt(0.0f),
	      dirty(true),
	      constantForceY(0.0f),
	      force(G3D::Vector3::zero()),
	      torque(G3D::Vector3::zero()),
	      impulse(G3D::Vector3::zero()),
	      rotImpulse(G3D::Vector3::zero())
	{
	}

	PV SimBody::getOwnerPV()
	{
		G3D::Vector3 cofmOffset = body->getCofmOffset();
		return pv.pvAtLocalOffset(G3D::Vector3(-cofmOffset.x, -cofmOffset.y, -cofmOffset.z));
	}

	// Adds a force at a world point, with the matching torque.
	inline void SimBody::accumulateForce(const G3D::Vector3& _force, const G3D::Vector3& worldPos)
	{
		updateIfDirty();
		force += _force;
		torque += (worldPos - pv.position.translation).cross(_force);
	}

	// Adds an impulse at a world point, with the matching rotational impulse.
	void SimBody::accumulateImpulse(const G3D::Vector3& _impulse, const G3D::Vector3& worldPos)
	{
		updateIfDirty();
		impulse += _impulse;
		rotImpulse += (worldPos - pv.position.translation).cross(_impulse);
	}

	inline void Quaternion::normalize()
	{
		*this *= 1.0f / magnitude();
	}

	// Reloads the simulation state from the body when it is dirty.
	void SimBody::update()
	{
		const G3D::Vector3 cofmOffset = body->getCofmOffset();
		pv = body->getPV().pvAtLocalOffset(cofmOffset);
		qOrientation = Quaternion(pv.position.rotation);
		qOrientation.normalize();
		angMomentum = pv.velocity.rotational * body->getBranchIWorld();
		massRecip = 1.0f / body->getBranchMass();
		momentRecip = G3D::Vector3(1.0f, 1.0f, 1.0f) / Math::toDiagonal(body->getBranchIBody());
		constantForceY = body->getBranchMass() * Units::kmsAccelerationToRbx(Constants::getKmsGravity()).y;
		dirty = false;
	}

	// Integrates one time step of momentum, velocity, position and orientation.
	void SimBody::step()
	{
		float dd1 = 0;
		float dd2 = 0;
		static G3D::Vector3 denormFix(9.9999997e-21f, 9.9999997e-21f, 9.9999997e-21f);
		updateIfDirty();
		angMomentum *= 0.99980003f;
		angMomentum += rotImpulse + torque * dt;
		pv.velocity.rotational = computeRotVel(pv.position.rotation, momentRecip, angMomentum) + denormFix;
		Quaternion qDot(Quaternion(pv.velocity.rotational, 0) * qOrientation * 0.5f);
		qOrientation += qDot * dt;
		qOrientation.normalize();
		qOrientation.toRotationMatrix(pv.position.rotation);
		const float& dt = this->dt;
		pv.velocity.linear += massRecip * (impulse + force * dt);
		pv.position.translation += pv.velocity.linear * dt;
		force = G3D::Vector3(0, constantForceY, 0);
		torque = G3D::Vector3(0, 0, 0);
		impulse = G3D::Vector3(0, 0, 0);
		rotImpulse = G3D::Vector3(0, 0, 0);
		angMomentum += denormFix;
		G3D::Vector3& lin = pv.velocity.linear;
		lin += denormFix;
	}

	const char sAccoutrement[] = "Accoutrement";
	const char sHat[] = "Hat";

	template <>
	Reflection::ClassDescriptor& Reflection::Described<Accoutrement, sAccoutrement,
	    FactoryProduct<Accoutrement, Instance, sAccoutrement> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), sAccoutrement);
		return descriptor;
	}

	template <>
	Reflection::ClassDescriptor&
	Reflection::Described<Hat, sHat, FactoryProduct<Hat, Accoutrement, sHat> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Accoutrement::classDescriptor(), sHat);
		return descriptor;
	}

	// Property descriptors.
	Reflection::PropDescriptor<Accoutrement, G3D::CoordinateFrame> prop_AttachmentPoint("AttachmentPoint", "Appearance",
	    &Accoutrement::getAttachmentPoint, &Accoutrement::setAttachmentPoint,
	    Reflection::PropertyDescriptor::STREAMING);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentPos("AttachmentPos", "Appearance",
	    &Accoutrement::getAttachmentPos, &Accoutrement::setAttachmentPos, Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentForward("AttachmentForward", "Appearance",
	    &Accoutrement::getAttachmentForward, &Accoutrement::setAttachmentForward, Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentUp("AttachmentUp", "Appearance",
	    &Accoutrement::getAttachmentUp, &Accoutrement::setAttachmentUp, Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, G3D::Vector3> prop_AttachmentRight("AttachmentRight", "Appearance",
	    &Accoutrement::getAttachmentRight, &Accoutrement::setAttachmentRight, Reflection::PropertyDescriptor::UI);
	Reflection::PropDescriptor<Accoutrement, int> prop_BackendAccoutrementState("BackendAccoutrementState",
	    "Appearance", &Accoutrement::getBackendAccoutrementState, &Accoutrement::setBackendAccoutrementState,
	    Reflection::PropertyDescriptor::STREAMING);

	Accoutrement::Accoutrement() : backendAccoutrementState(NOTHING)
	{
		setName(
		    sAccoutrement);
	}

	Accoutrement::~Accoutrement() {}

	const G3D::CoordinateFrame& Accoutrement::getAttachmentPoint() const
	{
		return attachmentPoint;
	}

	// INFERRED: noinline; 005b2510 calls 005b0920 out of line.
	__declspec(noinline) void Accoutrement::downFrom_InCharacter()
	{
		characterChildAdded.disconnect();
		characterChildRemoved.disconnect();
	}

	const G3D::Vector3 Accoutrement::getAttachmentPos() const
	{
		return attachmentPoint.translation;
	}

	const G3D::Vector3 Accoutrement::getAttachmentForward() const
	{
		return attachmentPoint.lookVector();
	}

	const G3D::Vector3 Accoutrement::getAttachmentUp() const
	{
		return attachmentPoint.upVector();
	}

	const G3D::Vector3 Accoutrement::getAttachmentRight() const
	{
		return attachmentPoint.rightVector();
	}

	// Forwards camera-near distance to children that care.
	void Accoutrement::onCameraNear(float distance)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			if (ICameraSubject* subject = dynamic_cast<ICameraSubject*>(getChild(i)))
				subject->onCameraNear(distance);
		}
	}

	// Draws selection highlights for renderable children.
	void Accoutrement::render3dSelect(Adorn* adorn, SelectState selectState)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			if (IRenderable* renderable = dynamic_cast<IRenderable*>(getChild(i)))
				renderable->render3dSelect(adorn, selectState);
		}
	}

	// Updates the backend wear state and notifies listeners.
	void Accoutrement::setBackendAccoutrementState(int value)
	{
		if (value != backendAccoutrementState)
		{
			backendAccoutrementState = (AccoutrementState)value;
			raisePropertyChanged(prop_BackendAccoutrementState);
		}
	}

	void Accoutrement::setDesiredState(AccoutrementState desiredState, const ServiceProvider* serviceProvider)
	{
		do
		{
			if (backendAccoutrementState < desiredState)
			{
				switch (backendAccoutrementState)
				{
					case IN_CHARACTER:
						upTo_Equipped();
						break;
					case IN_WORKSPACE:
						upTo_InCharacter();
						break;
					case HAS_HANDLE:
						upTo_InWorkspace();
						break;
					case NOTHING:
						connectTouchEvent();
						break;
					default:
						break;
				}
				setBackendAccoutrementState(backendAccoutrementState + HAS_HANDLE);
			}
			else if (desiredState < backendAccoutrementState)
			{
				switch (backendAccoutrementState)
				{
					case EQUIPPED:
						downFrom_Equipped();
						break;
					case IN_CHARACTER:
						downFrom_InCharacter();
						break;
					case IN_WORKSPACE:
						downFrom_InWorkspace();
						break;
					case HAS_HANDLE:
						downFrom_HasHandle();
						break;
					default:
						break;
				}
				setBackendAccoutrementState(backendAccoutrementState - HAS_HANDLE);
			}
		} while (desiredState != backendAccoutrementState);
	}

	// Welds the handle to the wearer's head and stops it colliding.
	void Accoutrement::upTo_Equipped()
	{
		handleTouched.disconnect();

		std::vector<boost::weak_ptr<PartInstance> > parts;
		PartInstance::findParts(this, parts);
		DragUtilities::unJoinFromOutsiders(parts);

		Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
		PartInstance* head = humanoid->getHead();
		PartInstance* handle = getHandle();
		if (handle)
			handle->setCanCollide(false);

		buildWeld(head, handle, humanoid->getTopOfHead(), attachmentPoint, "HeadWeld");
	}

	// Removes the head weld and places the dropped hat above the character.
	void Accoutrement::downFrom_Equipped()
	{
		ModelInstance* character = NULL;

		if (weld)
		{
			PartInstance* part = weld->getPart0();
			if (part)
				character = dynamic_cast<ModelInstance*>(part->getParent());

			weld->setParent(NULL);
			weld.reset();
		}

		if (Humanoid::modelIsCharacter(character))
		{
			G3D::CoordinateFrame cf = character->getLocation();
			G3D::Vector3 pos = cf.translation;
			pos.y += 4.0f;
			pos += cf.lookVector() * 8.0f;

			PartInstance* handle = getHandle();
			if (handle)
			{
				handle->setCanCollide(true);
				handle->moveToPoint(pos);
				handle->setRotationalVelocity(G3D::Vector3(1.0f, 1.0f, 1.0f));
			}
		}

		onCameraNear(999.0f);
		connectTouchEvent();
	}

	// Listens for the handle being touched, if there is a handle.
	void Accoutrement::connectTouchEvent()
	{
		if (PartInstance* handle = getHandle())
			handleTouched = PartInstance::event_Touched.connect(
			    handle, boost::bind(&Accoutrement::onEvent_HandleTouched, this, _1), 10);
		else
			handleTouched.disconnect();
	}

	// Lets a character with a torso and no accoutrement pick this one up when it touches the handle.
	// handleTouched.
	void Accoutrement::onEvent_HandleTouched(boost::shared_ptr<Instance> other)
	{
		if (backendAccoutrementState == IN_WORKSPACE)
		{
			Instance* character = other->getParent();

			if (Humanoid* humanoid = Humanoid::modelIsCharacter(character))
			{
				if (humanoid->getTorso() && !character->findFirstChildOfType<Accoutrement>())
					setParent(character);
			}
		}
	}

	// shared_ptr is released on return.
	void Accoutrement::onEvent_AddedBackend(boost::shared_ptr<Instance> child)
	{
		if (child.get() != this)
			updateDesiredState();
	}

	// Updates state when a child such as the weld is removed on the server.
	void Accoutrement::onEvent_RemovedBackend(boost::shared_ptr<Instance> child)
	{
		if (child.get() != this)
		{
			if (child.get() == weld.get())
				setDesiredState(NOTHING, ServiceProvider::findServiceProvider(this));
			updateDesiredState();
		}
	}

	// Drops every other accoutrement on the model into the workspace.
	void Accoutrement::dropAllOthers(ModelInstance* model, Accoutrement* accoutrement)
	{
		Workspace* workspace = Workspace::findWorkspace(model);
		if (workspace)
		{
			while (Accoutrement* other = model->findFirstChildOfType<Accoutrement>())
			{
				if (other != accoutrement)
					other->setParent(workspace);
			}
		}
	}

	void Accoutrement::setAttachmentPos(const G3D::Vector3& v)
	{
		setAttachmentPoint(G3D::CoordinateFrame(attachmentPoint.rotation, v));
	}

	Hat::Hat()
	{
		setName(
		    sHat);
	}

	// Loads XML properties but ignores the saved backend wear state.
	void Accoutrement::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
	{
		const Name* name = NULL;
		if (const XmlAttribute* attrib = propertyElement->findAttribute(name_name))
		{
			if (attrib->getValue(name))
			{
				if (name->name == "BackendAccoutrementState")
					return;
			}
		}
		Instance::readProperty(propertyElement, binder);
	}

	const PartInstance* Accoutrement::getHandleConst() const
	{
		return dynamic_cast<PartInstance*>(findFirstChildByName("Handle"));
	}

	const G3D::CoordinateFrame Accoutrement::getLocation() const
	{
		const PartInstance* handle = getHandleConst();
		return handle ? handle->getCoordinateFrame() : G3D::CoordinateFrame();
	}

	void Accoutrement::setAttachmentPoint(const G3D::CoordinateFrame& value)
	{
		if (value != attachmentPoint)
		{
			attachmentPoint = value;
			if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
				workspace->raiseDrawChanged();
			raisePropertyChanged(prop_AttachmentPoint);
			if (weld)
				weld->setC1(attachmentPoint);
		}
	}

	// Rebuilds the attachment point's rotation so that it faces along the given direction.
	void Accoutrement::setAttachmentForward(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = attachmentPoint;
		G3D::Vector3 oldX = c.rotation.getColumn(0);
		G3D::Vector3 oldY = c.rotation.getColumn(1);
		G3D::Vector3 z = -v.direction();
		G3D::Vector3 x = oldY.cross(z);
		x.unitize();
		G3D::Vector3 y = z.cross(x);
		y.unitize();
		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);
		setAttachmentPoint(c);
	}

	// The x87 order needs both copies of the first cross product.
	void Accoutrement::setAttachmentUp(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = attachmentPoint;
		G3D::Vector3 col0 = c.rotation.getColumn(0);
		G3D::Vector3 oldZ = c.rotation.getColumn(2);
		G3D::Vector3 y = v.direction();
		G3D::Vector3 yc = y;
		G3D::Vector3 oldX = col0;
		G3D::Vector3 z = oldX.cross(yc);
		z.unitize();
		G3D::Vector3 yy = y;
		G3D::Vector3 zc = z;
		G3D::Vector3 x = yy.cross(zc);
		x.unitize();
		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);
		setAttachmentPoint(c);
	}

	// The copies of the direction and the old column are needed for the x87 order.
	void Accoutrement::setAttachmentRight(const G3D::Vector3& v)
	{
		G3D::CoordinateFrame c = attachmentPoint;
		G3D::Vector3 col1 = c.rotation.getColumn(1);
		G3D::Vector3 oldZ = c.rotation.getColumn(2);
		G3D::Vector3 x = v.direction();
		G3D::Vector3 xc = x;
		G3D::Vector3 oldY = col1;
		G3D::Vector3 z = xc.cross(oldY);
		z.unitize();
		G3D::Vector3 xx = x;
		G3D::Vector3 zc = z;
		G3D::Vector3 y = zc.cross(xx);
		y.unitize();
		c.rotation.setColumn(0, x);
		c.rotation.setColumn(1, y);
		c.rotation.setColumn(2, z);
		setAttachmentPoint(c);
	}

	XmlElement* Accoutrement::write()
	{
		if (!writeUnlocked)
			return new XmlElement(tag_External, InstanceHandle(this));
		else
			return Instance::write();
	}

	// EQUIPPED with a torso, else NOTHING; IN_WORKSPACE when the parent is no character.
	Accoutrement::AccoutrementState Accoutrement::computeDesiredState(Instance* testParent)
	{
		Humanoid* humanoid = Humanoid::modelIsCharacter(testParent);
		if (!humanoid)
			return IN_WORKSPACE;
		if (!humanoid->getTorso())
			return NOTHING;
		return EQUIPPED;
	}

	Accoutrement::AccoutrementState Accoutrement::computeDesiredState()
	{
		if (!getHandleConst())
			return NOTHING;
		if (!Workspace::contextInWorkspace(this))
			return HAS_HANDLE;
		return computeDesiredState(getParent());
	}

	void Accoutrement::updateDesiredState()
	{
		setDesiredState(computeDesiredState(), ServiceProvider::findServiceProvider(this));
	}

	void Accoutrement::onAncestorChanged(const AncestorChanged& event)
	{
		const ServiceProvider* oldProvider = ServiceProvider::findServiceProvider(event.oldParent);
		const ServiceProvider* newProvider = ServiceProvider::findServiceProvider(event.newParent);
		if (oldProvider)
		{
			if (Network::Players::backendProcessing(oldProvider, true))
				setDesiredState(NOTHING, oldProvider);
			else
				backendAccoutrementState = NOTHING;
		}
		Instance::onAncestorChanged(event);
		if (newProvider && Network::Players::backendProcessing(newProvider, true))
			updateDesiredState();
	}

	// INFERRED: askSetParent is inline in Accoutrement.h; its address is taken to emit the out-of-line copy.
	bool (Accoutrement::* const accoutrementAskSetParentAnchor)(
	    const Instance*) const = (bool (Accoutrement::*)(const Instance*) const)0;

	// Watches the wearing character for children being added or removed.
	// INFERRED: noinline; setDesiredState calls 005b1e50 out of line.
	void Accoutrement::upTo_InCharacter()
	{
		characterChildAdded = Instance::event_childAdded.connect(
		    getParent(), boost::bind(&Accoutrement::onEvent_AddedBackend, this, _1), 10);
		characterChildRemoved = Instance::event_childRemoved.connect(
		    getParent(), boost::bind(&Accoutrement::onEvent_RemovedBackend, this, _1), 10);
	}

	// INFERRED: defining ~Accoutrement here emits the secondary-base adjustor thunk.

	// INFERRED: adjustor{196} thunk for a secondary base; emitted by defining the virtual ~Accoutrement out of line
	// (assumes the header declares it).

	// INFERRED: adjustor{16} thunk for a secondary base, emitted by the out-of-line ~Accoutrement.

	// INFERRED: getActiveDocDataModel (name for 004306c0 chosen from the function's behavior)
}

boost::shared_ptr<RBX::DataModel> getActiveDocDataModel()
{
	return activeDocDataModel;
}

namespace RBX
{
	void Hat::dropAll(ModelInstance* character)
	{
		Accoutrement::dropAllOthers(character, 0);
	}

	bool Accoutrement::writeUnlocked;

	namespace HUMAN
	{
		const char sFreefall[] = "Freefall";
		const char sJumping[] = "Jumping";
		const char sGettingUp[] = "GettingUp";

		// Fires FreeFalling and drops head and torso friction to zero.
		Freefall::Freefall(Humanoid* humanoid) : Base(humanoid, 300.0f, 50.0f), torsoFriction(0.0f), headFriction(0.0f)
		{
			Humanoid::event_FreeFalling.fire(humanoid, true);
			if (humanoid->getHead())
			{
				headFriction = humanoid->getHead()->getFriction();
				humanoid->getHead()->setFriction(0.0f);
			}
			if (humanoid->getTorso())
			{
				torsoFriction = humanoid->getTorso()->getFriction();
				humanoid->getTorso()->setFriction(0.0f);
			}
		}

		// Fires FreeFalling off and restores head and torso friction.
		Freefall::~Freefall()
		{
			Humanoid::event_FreeFalling.fire(getHumanoid(), false);
			if (getHumanoid()->getHead())
			{
				Humanoid* owner = getHumanoid();
				owner->getHead()->setFriction(headFriction);
			}
			if (getHumanoid()->getTorso())
			{
				Humanoid* owner = getHumanoid();
				owner->getTorso()->setFriction(torsoFriction);
			}
		}

		void Freefall::onStep(float dt, Controller* controller)
		{
			desiredYRotationalVelocity = controller->getValue(Controller::RIGHT_LEFT_INPUT) * 6.0f;
			desiredVelocity = computeWalkVelocity();
		}

		Jumping::Jumping(Humanoid* humanoid) : Base(humanoid)
		{
			value0c = 0.5f;
			Humanoid::event_Jumping.fire(humanoid, true);
		}

		Jumping::~Jumping()
		{
			Humanoid::event_Jumping.fire(getHumanoid(), false);
		}

		G3D::Vector3 clampAcceleration(
		    const G3D::Vector3& low, const G3D::Vector3& high, const G3D::Vector3& value)
		{
			return value.clamp(low, high);
		}

		// Pushes the body upward off the floor until it reaches jump speed, with a reaction on the floor.
		void Jumping::onComputeForce(float dt)
		{
			Flying::onComputeForce(dt);
			if (flag11)
				return;

			Body* body = getHumanoid()->getRootBody();
			if (!body)
			{
				flag11 = true;
				return;
			}
			float upwardForce = (50.0f - body->getVelocity().linear.y) * 5000.0f;
			if (upwardForce <= 0.0f)
			{
				flag11 = true;
				return;
			}
			if (!getFloorPrimitive())
				return;
			Body* floorBody = getFloorPrimitive()->getBody()->getRoot();
			dt = floorBody->getBranchMass();
			float mass = body->getBranchMass();
			dt = std::min(mass, dt) * upwardForce;
			float& force = dt;
			const float& branchForce = body->getBranchForce().y;
			if (force > branchForce)
			{
				force -= branchForce;
				G3D::Vector3 lift(0.0f, force, 0.0f);
				body->accumulateForceAtBranchCofm(lift);
				SimBody* floorSimBody = floorBody->getRootSimBody();
				lift.x = 0.0f;
				lift.y = -force;
				lift.z = 0.0f;
				if (floorSimBody)
					floorSimBody->accumulateForce(lift, floorTouchInWorld);
			}
		}

		// Turns and steers the falling body toward the desired velocity, with clamped torque and force.
		void Freefall::onComputeForce(float dt)
		{
			Balancing::onComputeForce(dt);
			Body* body = getHumanoid()->getRootBody();
			if (body)
			{
				float torqueY;
				{
					G3D::Vector3 iBody = Math::toDiagonal(body->getBranchIBody());
					torqueY = (desiredYRotationalVelocity - body->getVelocity().rotational.y) * iBody.y * 7500.0f;
				}
				torqueY -= body->getBranchTorque().y;
				float maxTorqueY;
				{
					G3D::Vector3 iBody = Math::toDiagonal(body->getBranchIBody());
					maxTorqueY = iBody.y * 120000.0f;
				}
				torqueY = G3D::clamp(torqueY, -maxTorqueY, maxTorqueY);
				body->accumulateTorque(G3D::Vector3(0.0f, torqueY, 0.0f));
				G3D::Vector3 accel = (desiredVelocity - body->getBranchVelocity().linear) * 1250.0f;
				G3D::Vector3 clamped = clampAcceleration(minMoveForce(), maxMoveForce(), accel);
				G3D::Vector3 force = clamped * body->getBranchMass();
				force.y = 0.0f;
				body->accumulateForceAtBranchCofm(force);
			}
		}

		GettingUp::GettingUp(Humanoid* humanoid) : Base(humanoid, 5000.0f, 300.0f)
		{
			Humanoid::event_GettingUp.fire(getHumanoid(), true);
		}

		GettingUp::~GettingUp()
		{
			Humanoid::event_GettingUp.fire(getHumanoid(), false);
		}
	}

	template<>
	const Name& Named<HUMAN::Balancing, HUMAN::sFreefall>::getName() const
	{
		return Name::declare<HUMAN::sFreefall>();
	}

	template<>
	const Name& Named<HUMAN::Balancing, HUMAN::sFlying>::getName() const
	{
		return Name::declare<HUMAN::sFlying>();
	}

	template<>
	const Name& Named<HUMAN::Flying, HUMAN::sJumping>::getName() const
	{
		return Name::declare<HUMAN::sJumping>();
	}

	template<>
	const Name& Named<HUMAN::Balancing, HUMAN::sGettingUp>::getName() const
	{
		return Name::declare<HUMAN::sGettingUp>();
	}
}
