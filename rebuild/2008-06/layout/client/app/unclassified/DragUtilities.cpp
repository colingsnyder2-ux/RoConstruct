// RBX::DragUtilities::unJoinAndSetDragging 0060ee30 (2008-06 DragUtilities unit, after join 0060ed40; callers
// MegaDragger::startDragging 0060de00 / continueDragging 0060dd60). Declared in tool/DragUtilities.h, defined by no
// other unit; its own unit only because DragUtilitiesJoin.cpp (flags copied from it) is not owned by this batch.
// Statement shape after the 2007 openrbx tool/DragUtilities.cpp. Callees: unJoinFromOutsiders 0060ec60, weak_ptr
// lock 005cab00 (folded), PartInstance::nonNullInWorkspace 005995f0 (shared_ptr by value), setDragging 0059dd20.
#include "tool/DragUtilities.h"
#include "v8datamodel/PartInstance.h"

namespace RBX
{
	// 0060ee30
	void DragUtilities::unJoinAndSetDragging(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		unJoinFromOutsiders(parts);

		for (unsigned int i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();

			if (PartInstance::nonNullInWorkspace(part))
				part->setDragging(true);
		}
	}
}

// RBX::DragUtilities::unJoinFromOutsiders (2008-06 DragUtilities unit, flags of DragUtilitiesJoin.cpp).
// Identity: registry 0060ec60 ?unJoinFromOutsiders@DragUtilities@RBX@@SAXABV?$vector@V?$weak_ptr@VPartInstance@RBX@@@boost@@...@Z;
// callees partsToPrimitives 0060eb30 and World 005ead30, which calls World::destroyJoints(Primitive*, set*) 005ea3f0
// (so 005ead30 is destroyJointsToWorld); caller DragUtilities::unJoinAndSetDragging. Donor tools/rbxgs
// tool/DragUtilities.cpp body (RBXASSERT compiled out).
#include "v8world/World.h"

namespace RBX
{
	// 0060ec60
	void DragUtilities::unJoinFromOutsiders(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		G3D::Array<Primitive*> primitives;
		World* world = partsToPrimitives(parts, primitives);

		if (world)
			world->destroyJointsToWorld(primitives);
	}
}

// RBX::DragUtilities::joinToOutsiders (2008-06 DragUtilities unit, flags of DragUtilitiesJoin.cpp).
// Identity: the registry gives 0060ecd0 the same decorated name as 0060ec60 (unJoinFromOutsiders), but 0060ecd0 calls
// World 005eae10, which calls World::createJoints(Primitive*, set*) 005ea4d0 (so 005eae10 is createJointsToWorld),
// and its only caller is 0060ef30, the body that clears dragging and zeroes the velocities (joinAndStopDragging,
// which the donor starts with joinToOutsiders). Donor tools/rbxgs tool/DragUtilities.cpp body.

namespace RBX
{
	// 0060ecd0 ?joinToOutsiders@DragUtilities@RBX@@SAXABV?$vector@V?$weak_ptr@VPartInstance@RBX@@@boost@@...@Z
	void DragUtilities::joinToOutsiders(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		G3D::Array<Primitive*> primitives;
		World* world = partsToPrimitives(parts, primitives);

		if (world)
			world->createJointsToWorld(primitives);
	}

	// 0060ef30 ?joinAndStopDragging@DragUtilities@RBX@@SAXABV?$vector@V?$weak_ptr@VPartInstance@RBX@@@boost@@...@Z
	// (registry placeholder func_0060ef30). Identity: its first call is joinToOutsiders 0060ecd0 (whose only caller it
	// is), then per part weak_ptr lock 005cab00, PartInstance::nonNullInWorkspace 005995f0, setDragging(false) 0059dd20
	// and, for a single part, setLinearVelocity 0059da10 / setRotationalVelocity 0059dad0 with the inline
	// G3D::Vector3::zero() static (guard 0096f050, value 0096f044); called by ~MegaDragger 0060e700. Donor
	// tools/rbxgs tool/DragUtilities.cpp body.
	void DragUtilities::joinAndStopDragging(const std::vector<boost::weak_ptr<PartInstance> >& parts)
	{
		joinToOutsiders(parts);

		for (size_t i = 0; i < parts.size(); i++)
		{
			boost::shared_ptr<PartInstance> part = parts[i].lock();
			if (PartInstance::nonNullInWorkspace(part))
			{
				part->setDragging(false);
				if (parts.size() == 1)
				{
					part->setLinearVelocity(G3D::Vector3::zero());
					part->setRotationalVelocity(G3D::Vector3::zero());
				}
			}
		}
	}
}
