// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8kernel/Body2008.h"
#include "v8world/Joints2008.h"
#include "v8world/Contact2008.h"
#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly of v8world/AssemblyLayout.h
#include "v8world/AssemblyLayout.h"
#include "v8world/IMoving.h"
#include "v8world/World2008.h"
#include "v8world/Primitive2008.h"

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

	G3D::Vector3 Primitive::clipToSafeSize(const G3D::Vector3& newSize)
	{
		G3D::Vector3 answer = newSize.min(G3D::Vector3(512.0f, 512.0f, 512.0f));
		const float maxVolume = 1000000.0f;
		if (answer.x * answer.y * answer.z > maxVolume)
			answer.y = floor(maxVolume / (answer.x * answer.z));
		return answer;
	}

	void Primitive::setMassInertia(float mass)
	{
		body->setMass(mass);
		body->setMoment(geometry->getMoment(mass));
		JointK.setDirty();
	}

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

	// 005e7560: getAssembly without the NULL check
	Assembly* Primitive::getAssemblyNoCheck() const
	{
		return clump->getAssembly();
	}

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
						world->ticklePrimitive(this, 0);
				}
			}
		}
	}

	RigidJoint* Primitive::getFirstRigidAt(Edge* start)
	{
		while (start != NULL)
		{
			if (RigidJoint::isRigidJoint(start))
				return static_cast<RigidJoint*>(start);

			start = getNextJoint(static_cast<Joint*>(start));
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

	void EdgeList::insertEdge(Edge* e)
	{
		e->setIndex(owner, edges.size());
		edges.append(e);
		otherPrimitives.append(e->otherPrimitive(owner));
	}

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
}

#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8kernel/Connector2008.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/Constants.h"
#include "v8world/Ball2008.h"
#include "v8world/Block2008.h"

namespace RBX
{
	bool BallBlockContact::computeIsColliding(float overlapIgnored)
	{
		int onBorder;
		G3D::Vector3int16 clip;
		G3D::Vector3 projectionInBlock;
		return computeIsColliding(onBorder, clip, projectionInBlock, overlapIgnored);
	}

	void Contact::onPrimitiveContactParametersChanged()
	{
		Primitive* prim0 = getPrimitive(0);
		Primitive* prim1 = getPrimitive(1);

		kFriction = std::min(prim0->getFriction(), prim1->getFriction());
		float elasticity = std::min(prim0->getElasticity(), prim1->getElasticity());

		jointK = std::min(prim0->getJointK(), prim1->getJointK());
		elasticJointK = Constants::getElasticMultiplier(elasticity) * jointK;
	}

	int Contact::contactPairMatches;    // 0097b880 (++ by BlockBlockContact 00607d3b)
	int Contact::contactPairMisses;     // 0097b884 (++ by 00607d07)
	int Contact::contactFeatureMatches; // 0097b888 (++ by 00607588)
	int Contact::contactFeatureMisses;  // 0097b88c (++ by 00607548)

	float Contact::contactPairHitRatio()
	{
		int sum = contactPairMatches + contactPairMisses;
		if (sum == 0)
			return -1.0f;
		else
			return (float)contactPairMatches / sum;
	}

	ContactConnector* Contact::createConnector(Body* b0, Body* b1)
	{
		ContactConnector* answer = new ContactConnector(jointK, elasticJointK, kFriction);
		answer->setBody(0, b0);
		answer->setBody(1, b1);
		getKernel()->insertConnector(answer);
		return answer;
	}

	bool Contact::step(int uiStepId)
	{
		bool result = stepContact();
		if (result)
		{
			if (lastContactStep == -1)
				Primitive::onNewTouch(getPrimitive(0), getPrimitive(1));
			lastContactStep = uiStepId;
		}
		else if (lastContactStep < uiStepId)
		{
			lastContactStep = -1;
		}
		return result;
	}

	bool Contact::computeIsAdjacent(float spaceAllowed)
	{
		if (computeIsColliding(spaceAllowed))
			return false;
		else
			return computeIsColliding(-spaceAllowed);
	}
}

void RBX::Primitive::setSurfaceType(RBX::NormalId index, RBX::SurfaceType value)
{
	if (surfaceType[index] != value)
		surfaceType[index] = value;
}

#define NATIVE_CLUMP_DECL

namespace RBX
{
}

#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly of v8world/AssemblyLayout.h

namespace RBX
{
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

}

struct S_func_005e7440
{
	char pad0[8];
	int m_x;
	int* f();
};

int* S_func_005e7440::f()
{
	return &m_x;
}

namespace RBX
{
	// 005e7ae0 (INFERRED name, see Primitive2008.h): joints.edges[i] (data at +0x38), cast to Joint.
	Joint* Primitive::getJoint(int i) const
	{
		return rbx_static_cast<Joint*>(joints.edges[i]);
	}

}

#undef _RELEASEASSERT

namespace RBX
{
	// 005e7bd0: contacts.edges (+0x18 + 0x4: data +0x1c, size +0x20), first element or NULL.
	Contact* Primitive::getFirstContact()
	{
		return contacts.edges.size() > 0 ? static_cast<Contact*>(contacts.edges[0]) : NULL;
	}
}

#undef _RELEASEASSERT

namespace RBX
{
	// 005e7580: geometry (+0x9c) slot 2 (getGeometryType) == GEOMETRY_BALL, Constants::getJointK 00649730 with the
	// grid size at geometry +0x4.
	float Primitive::computeJointK() const
	{
		Geometry::GeometryType type = geometry->getGeometryType();
		return Constants::getJointK(geometry->getGridSize(), type == Geometry::GEOMETRY_BALL);
	}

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

}

#undef _RELEASEASSERT

namespace RBX
{
	// INFERRED: file-local helper (no code of its own). The 2008 awake test of the assembly reached through the clump
	// (+0x24) and its SleepInfo (+0x18): NULL -> not awake, then state AWAKE 3, RECURSIVE_WAKE_PENDING 1 or WAKE_PENDING 2
	// in that order (005e74e3..005e74fc, the same order as the SleepStage isMoving inline of 0064bc60).
	static inline bool clumpIsMoving(Clump* clump)
	{
		int state = AssemblyLayout::getSleepStatus(reinterpret_cast<AssemblyLayout::ClumpFields*>(clump)->assembly);
		return state == 3 || state == 1 || state == 2;
	}

	// twice): both clumps (+0x5c) read first, myOwner (+0xa4) IMoving slot 1 reportTouches, then the awake test of
	// either clump's assembly and World::onPrimitiveTouched 005e98c0 through world (+0x58).
	void newTouch(Primitive* touch, Primitive* touchOther)
	{
		Clump* clumpTouch = touch->getClump();
		Clump* clumpOTouch = touchOther->getClump();

		if (touch->getOwner()->reportTouches() && (clumpIsMoving(clumpTouch) || clumpIsMoving(clumpOTouch)))
		{
			touch->getWorld()->onPrimitiveTouched(touch, touchOther);
		}
	}

	// 005e7420: writes +0x14 only while world (+0x58) is NULL.
	void Primitive::setUnknown0x14(int value)
	{
		if (value != unknown0x14 && world == NULL)
			unknown0x14 = value;
	}

	// 005e7470 (declared INFERRED in Primitive2008.h, callers TreeStage 00669b83 /
	// 00669b9a): the depth of the primitive's body (+0xa0) in its body tree. The first level is inline (body parent
	// +0x14); the parent's depth comes from the recursive Body body 005e7370 (Body2008.h getDepth, plus one).
	// NEAR MISS (same 26 bytes, register choice only: the target keeps the body in ecx). A scratch build with the
	// Body2008.h proposal (getDepth defined inline in the class, `parent ? parent->getDepth() + 1 : 1`) and
	// this body as `return body->getDepth();` is byte-identical: the 2008 Body getDepth is a header inline whose
	// out-of-line COMDAT copy is 005e7370. Rejected here: explicit parent test (eax/ecx swap), double getParent(),
	// local reassignment (all the same swap).
	int Primitive::getBodyDepth() const
	{
		const Body* parent = body->getParent();
		return parent ? parent->getDepth() + 1 : 1;
	}

	// 005e7850: surfaceType[id] at +0xb8 + 4 * id.

	// 005e7910: out-of-line ~EdgeList: the two G3D::Array destructors (otherPrimitives +0x10, then edges +0x4;
	// G3D::System::alignedFree 00507d20), with an EH frame.

	// 005e7c10 (`ret 4`; callers getFirstRigid 005e7c80 and getNextRigid 005e7ca0): the first rigid joint (weld / snap) from
	// `start` on, walking the joint edges with getNextJoint (inline: edge index + 1 against joints.edges.size()).

#ifdef PRIMITIVE_HEADER_DECLARES_GETFIRSTRIGID
	RigidJoint* Primitive::getFirstRigid()
	{
		return getFirstRigidAt(joints.edges.size() > 0 ? joints.edges[0] : NULL);
	}
#endif

	// 005e7ce0 (74 B, cdecl; declared INFERRED in Primitive2008.h): the joint twin
	// of getContact 005e7d30 below (same shape on joints: size +0x3c, otherPrimitives data +0x44, edges data +0x38).
	// RBXWorldRecovery_005e9170.cpp. No other native unit defines it.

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

}

#undef _RELEASEASSERT
#define NATIVE_CLUMP_DECL

// 005e6040

void __cdecl update(struct Body* a, struct Joint* j, struct Body* c)
{
	RBX::Primitive* parentPrim = reinterpret_cast<RBX::Primitive*>(a);
	RBX::Primitive* childPrim = reinterpret_cast<RBX::Primitive*>(c);
	RBX::RigidJoint* joint = reinterpret_cast<RBX::RigidJoint*>(j);
	childPrim->getBody()->setMeInParent(joint->getChildInParent(parentPrim, childPrim));
}

// INFERRED: sub_005e7490 (placeholder name for 005e7490)

#define NATIVE_PRIMITIVE_NATIVE_BODY

namespace RBX
{
	Primitive* sub_005e7490(Edge* edge)
	{
		Primitive* result = edge->getPrimitive(0);
		Primitive* other = edge->getPrimitive(1);
		if (other && result->getBody()->getParent() != other->getBody())
			result = other;
		return result;
	}
}

#undef _RELEASEASSERT

namespace RBX
{
	EdgeList::~EdgeList() {}
	float Primitive::getRadius() const { return geometry->getRadius(); }
}

// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
// v8world/Contact2008.h / Joints2008.h (Edge on IPipelined2008.h) for the rbx_static_casts below, and Constants from
#include "v8world/Contact2008.h"
#include "v8world/Joints2008.h"
#include "v8world/World2008.h"

namespace RBX
{
	void newTouch(Primitive* touch, Primitive* touchOther);

	// and 0064a95a. It sits right before the Primitive-unit statics from 0097abc4.
	bool Primitive::disableSleep = false;

	// 005e8770
	Primitive::Primitive(Geometry::GeometryType geometryType)
	    : guidSetExternally(false),
	      unknown0x14(1),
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

	// two getCoordinateFrame inlines (updatePV 00599360 twice), geometry (+0x9c) slot 5 getCenterToCorner, expand(0.01f
	// 0082748c). NEAR MISS (197 B, same size): only the x87 operand order of the three c + r adds differs (target x: r + c,
	// y/z: c + r); writing r + c, a named corner local, or a file-local helper did not change it.
	Extents Primitive::computeFuzzyExtents() const
	{
		const G3D::Matrix3& rotation = body->getCoordinateFrame().rotation;
		const G3D::Vector3& translation = body->getCoordinateFrame().translation;

		Extents extents = Extents::fromCenterCorner(translation, geometry->getCenterToCorner(rotation));
		extents.expand(0.01f);

		return extents;
	}

	#pragma auto_inline(off)
const Extents& Primitive::getFastFuzzyExtents() const
	{
		if (fuzzyExtentsStateId != body->getStateIndex())
		{
			fuzzyExtents = computeFuzzyExtents();
			fuzzyExtentsStateId = body->getStateIndex();
		}

		return fuzzyExtents;
	}

	// CoordinateFrame::toObjectSpace(Ray) 00518970, geometry slot 8 hitTest, pointToWorldSpace 004766a0.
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

	#pragma auto_inline(on)
void Primitive::setController(Controller* _controller)
	{
		if (!_controller)
			_controller = NullController::getStaticNullController();

		if (controller != _controller)
			controller = _controller;
	}

	// INFERRED: 2008-layout Primitive setters beating 2007-layout client_app_v8world_V8worldMiscI.cpp.obj
	// (whose setClump wrote to +0x2c, smashing contacts.otherPrimitives.num and leaving +0x5c clump NULL).

	void Primitive::setFriction(float _friction)
	{
		if (_friction != friction)
		{
			friction = _friction;
			if (world)
				world->onPrimitiveContactParametersChanged(this);
		}
	}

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

}

template class G3D::Array<RBX::Edge*>;

namespace RBX
{
	Contact* Primitive::getContact(int i)
	{
		return static_cast<Contact*>(contacts.edges[i]);
	}
}

#undef _RELEASEASSERT

namespace RBX
{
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
}

#undef _RELEASEASSERT

namespace RBX
{
	// 005e7450: Guid::assign(Data) 005a8200 on guid +0x8 (Data passed by value), then guidSetExternally +0x10.

	// 005e7550: clump +0x5c.
	void Primitive::setClump(Clump* set)
	{
		if (set != clump)
			clump = set;
	}

	// 005e75b0: canCollide +0xac; world +0x58 -> World 005e9460 (tail jump).
	void Primitive::setCanCollide(bool value)
	{
		if (value != canCollide)
		{
			canCollide = value;
			if (world)
				world->onPrimitiveCanCollideChanged(this);
		}
	}

	// 005e75e0: +0xab, no notification.
	void Primitive::setCanSleep(bool _canSleep)
	{
		if (_canSleep != canSleep)
			canSleep = _canSleep;
	}

	// 005e7600: friction +0xb0; World::onPrimitiveContactParametersChanged 005e9190 (tail jump).

	// 005e7640: elasticity +0xb4; World::onPrimitiveContactParametersChanged 005e9190 (tail jump).

	// 005e7680: normalIdToMatrix3 005ec800, normalIdToVector3 005ec570, gridSize at geometry (+0x9c) +0x4.
	G3D::CoordinateFrame Primitive::getFaceCoordInObject(NormalId objectFace)
	{
		return G3D::CoordinateFrame(
		    normalIdToMatrix3(objectFace), normalIdToVector3(objectFace) * geometry->getGridSize());
	}

	// 005e76f0: Face::fromExtentsSide of the local extents (+-gridSize / 2).
	Face Primitive::getFaceInObject(NormalId objectFace)
	{
		return Face::fromExtentsSide(getExtentsLocal(), objectFace);
	}

	// 005e7760: body +0xa0, Body::setVelocity 00614040 (tail jump).
	void Primitive::setVelocity(const Velocity& vel)
	{
		body->setVelocity(vel);
	}
}