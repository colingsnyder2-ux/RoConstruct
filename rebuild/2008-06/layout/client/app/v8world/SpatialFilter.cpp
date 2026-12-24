// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef _RELEASEASSERT
#include "v8kernel/Body2008.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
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
