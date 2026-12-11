// =============================================================================
// Primitive__AppUnit5E4Primitive.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/Primitive__AppUnit5E4Primitive.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#undef _RELEASEASSERT
#include "v8world/Contact2008.h"
#include "v8world/Primitive2008.h"
#include "v8kernel/Constants.h"
#include "v8world/IMoving.h"
#include "v8world/World2008.h"
#include "v8world/AssemblyLayout.h"
#include "v8world/Joints2008.h"   // complete Joint (Edge subclass) for getJoint 005e7ce0
#include "v8kernel/Body2008.h"   // Body::getParent / sub_005e7370 (Body +0x14 parent) for getBodyDepth 005e7470

namespace RBX
{
	// INFERRED: file-local helper (no code of its own). The 2008 awake test of the assembly reached through the clump
	static inline bool clumpIsMoving(Clump* clump)
	{
		int state = AssemblyLayout::getSleepStatus(reinterpret_cast<AssemblyLayout::ClumpFields*>(clump)->assembly);
		return state == 3 || state == 1 || state == 2;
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

	void Primitive::setUnknown0x14(int value)
	{
		if (value != unknown0x14 && world == NULL)
			unknown0x14 = value;
	}

	// 005e7470 (registry placeholder func_005e7470; declared INFERRED in Primitive2008.h, callers TreeStage 00669b83 /
	int Primitive::getBodyDepth() const
	{
		const Body* parent = body->getParent();
		return parent ? parent->sub_005e7370() + 1 : 1;
	}

	void Primitive::onNewTouch(Primitive* p0, Primitive* p1)
	{
		newTouch(p0, p1);
		newTouch(p1, p0);
	}

	float Primitive::computeJointK() const
	{
		Geometry::GeometryType type = geometry->getGeometryType();
		return Constants::getJointK(geometry->getGridSize(), type == Geometry::GEOMETRY_BALL);
	}

	void Primitive::setSurfaceType(NormalId id, SurfaceType newSurfaceType)
	{
		if (surfaceType[id] != newSurfaceType)
			surfaceType[id] = newSurfaceType;
	}

	EdgeList::~EdgeList()
	{
	}

	Contact* Primitive::getFirstContact()
	{
		return contacts.edges.size() > 0 ? static_cast<Contact*>(contacts.edges[0]) : NULL;
	}

	RigidJoint* Primitive::getFirstRigidAt(Edge* start)
	{
		for (Joint* joint = static_cast<Joint*>(start); joint != NULL; )
		{
			if (RigidJoint::isRigidJoint(joint))
				return static_cast<RigidJoint*>(joint);

			int i = joint->getIndex(this) + 1;
			Edge* next = i < joints.edges.size() ? joints.edges[i] : NULL;
			joint = static_cast<Joint*>(next);
		}
		return NULL;
	}

#ifdef PRIMITIVE_HEADER_DECLARES_GETFIRSTRIGID
	RigidJoint* Primitive::getFirstRigid()
	{
		return getFirstRigidAt(joints.edges.size() > 0 ? joints.edges[0] : NULL);
	}
#endif

	// 005e7ce0 (74 B, cdecl; registry placeholder func_005e7ce0; declared INFERRED in Primitive2008.h): the joint twin
	Joint* Primitive::getJoint(Primitive* p0, Primitive* p1)
	{
		Primitive* least = p0->joints.edges.size() < p1->joints.edges.size() ? p0 : p1;
		Primitive* other = least == p0 ? p1 : p0;
		for (int i = 0; i < least->joints.edges.size(); ++i)
		{
			if (least->joints.otherPrimitives[i] == other)
				return static_cast<Joint*>(least->joints.edges[i]);
		}
		return NULL;
	}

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

	float Primitive::getRadius() const
	{
		return geometry->getRadius();
	}
}
