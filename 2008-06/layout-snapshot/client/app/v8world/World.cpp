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

// removed: dead (OPT:REF), no original identity: World::createJoints
// removed: dead (OPT:REF), no original identity: World::destroyJoints
// removed: dead (OPT:REF), no original identity: World::doBreakJoints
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

// removed: dead (OPT:REF), no original identity: World::insertJoint
// removed: dead (OPT:REF), no original identity: World::notifyAssemblyPhysics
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
// removed: dead (OPT:REF), no original identity: World::ticklePrimitive
}
