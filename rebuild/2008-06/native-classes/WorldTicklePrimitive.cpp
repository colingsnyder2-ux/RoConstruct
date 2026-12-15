// native-flags: /I{headers}/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/engine-world
// 2008-06 native RBX::World::ticklePrimitive (005e9410); includes as RBXWorldRecovery_005e9170.cpp.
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
	// 005e9410: the primitive's assembly (005e7570), the SLEEP_STAGE (5) found by the findStage walk from the first stage
	// (+0x88), then SleepStage::onWakeUpRequest 0064b890 (assembly, flag). Nothing happens without an assembly.
		void World::ticklePrimitive(Primitive* p, bool value)
	{
		Assembly* assembly = p->getAssembly();
		if (assembly)
			static_cast<SleepStage*>(jointStage->findStage(IStage::SLEEP_STAGE))->onWakeUpRequest(assembly, value);
	}





}
