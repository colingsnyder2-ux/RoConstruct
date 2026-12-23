// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /I{headers}/variants/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /DNDEBUG /D_MBCS /I{headers}/engine-world
#undef _RELEASEASSERT
#include "v8world/World.h"
#include "v8world/ContactManager.h"
#include "v8world/Contact.h"
#include "v8world/IWorldStage.h"
#include "v8world/JointStage2008.h"
#include "v8world/CleanStage2008.h"

namespace RBX
{
	void World::joinAll()
	{
		for (int i = 0; i < primitives.size(); i++)
			createJoints(primitives[i], NULL); // = createJoints(Primitive*) inlined (it is a tail call into the two-argument overload)
	}
}
