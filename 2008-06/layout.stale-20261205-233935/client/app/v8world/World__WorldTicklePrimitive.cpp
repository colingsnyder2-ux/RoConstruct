// =============================================================================
// World__WorldTicklePrimitive.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/World__WorldTicklePrimitive.cpp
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
	void World::ticklePrimitive(Primitive* p, bool value)
	{
		Assembly* assembly = p->getAssembly();
		if (assembly)
			static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE))->onWakeUpRequest(assembly, value);
	}
}
