// =============================================================================
// World.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/World.cpp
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
#define NATIVE_WORLD_LAYOUT
#include <set>
#include <G3D/Array.h>
#include "v8kernel/IPipelined2008.h"
#include "v8kernel/Body2008.h"
#include "v8world/Geometry2008.h"
#include "util/Extents.h"
#include "AppUnit658/Edge.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/World2008.h"
#include "v8world/ContactManager2008.h"
#include "v8world/JointStage2008.h"
#include "v8world/CleanStage2008.h"
#include "v8world/IWorldStage.h"
#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly (assemblyPrimBegin 005e5fa0 / End 005e5fc0)
#include "v8world/AssemblyLayout.h"
#include "v8world/SleepStage2008.h" // SleepStage::getAwakeAssemblies for computeFallen 005e9c40

namespace RBX
{
	class JointBuilder
	{
	public:
		static Joint* canJoin(Primitive* p0, Primitive* p1);
	};

	static bool inIgnoreGroup(std::set<Primitive*>* ignoreGroup, Primitive* p)
	{
		return ignoreGroup != NULL && ignoreGroup->find(p) != ignoreGroup->end();
	}

	void World::createJoints(Primitive* p, std::set<Primitive*>* ignoreGroup)
	{
		this->numLinkCalls++;
		this->tempPrimitives.fastClear();
		this->contactManager->getPrimitivesTouchingExtents(p->getFastFuzzyExtents(), p, this->tempPrimitives);

		for (int i = 0; i < this->tempPrimitives.length(); i++)
		{
			Primitive* currentPrim = this->tempPrimitives[i];

			if (!inIgnoreGroup(ignoreGroup, currentPrim))
			{
				if (!Primitive::getJoint(p, currentPrim))
				{
					Joint* canJoin = JointBuilder::canJoin(p, currentPrim);
					if (canJoin)
					{
						this->insertJoint(canJoin);
						this->inJointNotification = true;
						Notifier<World, AutoJoin>::raise(AutoJoin(canJoin));
						this->inJointNotification = false;
					}
				}
			}
		}
	}

	void World::destroyJoints(Primitive* p, std::set<Primitive*>* ignoreGroup)
	{
		for (int i = p->getNumJoints() - 1; i >= 0; i--)
		{
			Joint* j = p->getJoint(i);
			Joint::JointType jointType = j->getJointType();
			if (jointType != Joint::FREE_JOINT && jointType != Joint::ANCHOR_JOINT)
			{
				Primitive* otherPrim = j->otherPrimitive(p);
				if (!inIgnoreGroup(ignoreGroup, otherPrim))
				{
					this->inJointNotification = true;
					Notifier<World, AutoDestroy>::raise(AutoDestroy(j));
					this->inJointNotification = false;
				}
			}
		}
	}

	void World::onAssemblyExtentsChanged(Assembly* a)
	{
		PrimIterator end = a->assemblyPrimEnd();

		for (PrimIterator it = a->assemblyPrimBegin(); it != end; ++it)
		{
			contactManager->onPrimitiveExtentsChanged(*it);
		}
	}
	void World::doBreakJoints()
	{
		std::set<Joint*>::iterator it = breakableJoints.begin();

		while (it != breakableJoints.end())
		{
			Joint* joint = *it;
			++it;

			if (joint->inKernel() && joint->isBroken())
			{
				this->inJointNotification = true;
				Notifier<World, AutoDestroy>::raise(AutoDestroy(joint));
				this->inJointNotification = false;
			}
		}
	}

	// INFERRED: file-local helper (no code of its own): the 2008 moving test of an assembly (SleepInfo +0x18 behind a NULL
	// test, states AWAKE 3 / RECURSIVE_WAKE_PENDING 1 / WAKE_PENDING 2 in that order, as the SleepStage isMoving inline).
	static inline bool assemblyIsMoving(Assembly* a)
	{
		int state = AssemblyLayout::getSleepStatus(a);
		return state == 3 || state == 1 || state == 2;
	}

	void World::sub_005e9550(int unused)
	{
		for (int i = 0; i < primitives.size(); i++)
		{
			Primitive* p = primitives[i];
			Assembly* a = p->getAssembly();
			bool moving = assemblyIsMoving(a);

			if (moving && p != a->getRootClump()->getRootPrimitive())
				continue;

			p->getCoordinateFrame();

			if (!moving)
				p->getFastFuzzyExtents();
		}
	}

	void World::sub_005e9bb0()
	{
		unknownB8.resize(0);

		for (int i = 0; i < primitives.size(); i++)
		{
			Primitive* p = primitives[i];
			Assembly* a = p->getAssembly();

			if (assemblyIsMoving(a))
			{
				unknownB8.append(p);

				if (p != a->getRootClump()->getRootPrimitive())
					p->getCoordinateFrame();

				p->getFastFuzzyExtents();
			}
		}
	}

	void World::computeFallen(G3D::Array<Primitive*>& fallen) const
	{
		const SleepStage::AssemblySet& awake = static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE))->getAwakeAssemblies();

		for (SleepStage::AssemblySet::const_iterator cIt = awake.begin(); cIt != awake.end(); cIt++)
		{
			Assembly* assembly = *cIt;

			if (assembly->getRootClump()->getRootPrimitive()->getCoordinateFrame().translation.y < -500.0f)
			{
				PrimIterator pEnd = assembly->assemblyPrimEnd();

				for (PrimIterator it = assembly->assemblyPrimBegin(); it != pEnd; ++it)
				{
					Primitive* p = *it;

					if (p->getCoordinateFrame().translation.y < -500.0f)
						fallen.append(p);
				}
			}
		}
	}

	void World::insertPrimitive(Primitive* p)
	{
		primitives.fastAppend(p);
		p->world = this;

		static_cast<CleanStage*>(jointStage)->onPrimitiveAdded(p);
		contactManager->onPrimitiveAdded(p);
	}

	void World::removePrimitive(Primitive* p)
	{
		destroyJoints(p, NULL);

		contactManager->onPrimitiveRemoved(p);

		static_cast<CleanStage*>(jointStage)->onPrimitiveRemoving(p);

		primitives.fastRemove(p);

		p->world = NULL;
	}

	void World::insertJoint(Joint* j)
	{
		Primitive* p0 = j->getPrimitive(0);
		Primitive* p1 = j->getPrimitive(1);

		if (p0 && p1 && p0 != p1)
		{
			if (Joint* existing = Primitive::getJoint(p0, p1))
				destroyJoint(existing);
		}

		static_cast<IWorldStage*>(jointStage)->onEdgeAdded(j);
		numJoints++;
		// the set insert takes the address of the incoming argument slot (no copy), so the openrbx inline helper is open-coded
		if (j->isBreakable())
			breakableJoints.insert(j);
	}

	// the +0x40 (AssemblyPhysicsOn) or +0x60 (AssemblyPhysicsOff) notifier base. INFERRED name; see World2008.h.
	void World::notifyAssemblyPhysics(Assembly* a, bool on)
	{
		Primitive* root = a->getRootClump()->getRootPrimitive();

		if (on)
		{
			AssemblyPhysicsOn e;
			e.primitive = root;
			Notifier<World, AssemblyPhysicsOn>::raise(e);
		}
		else
		{
			AssemblyPhysicsOff e;
			e.primitive = root;
			Notifier<World, AssemblyPhysicsOff>::raise(e);
		}
	}
}

#undef _RELEASEASSERT
#define NATIVE_WORLD_LAYOUT

namespace RBX
{
	// INFERRED: file-local copy of the openrbx 2007 inline World::removeFromBreakable (World2008.h does not declare it).
	static inline void removeFromBreakable(std::set<Joint*>& breakableJoints, Joint* j)
	{
		if (j->isBreakable())
			breakableJoints.erase(j);
	}

	void World::removeJoint(Joint* j)
	{
		removeFromBreakable(breakableJoints, j);

		// INFERRED: World2008.h types jointStage as IStage* (2008: a CleanStage); the call is IWorldStage slot 5.
		static_cast<IWorldStage*>(jointStage)->onEdgeRemoving(j);

		numJoints--;
	}
}

#undef _RELEASEASSERT
#define NATIVE_WORLD_LAYOUT
#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly (assemblyPrimBegin 005e5fa0 / End 005e5fc0)

namespace RBX
{
	void World::ticklePrimitive(Primitive* p, bool value)
	{
		Assembly* assembly = p->getAssembly();
		if (assembly)
			static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE))->onWakeUpRequest(assembly, value);
	}
}
