// native-flags: /I{headers}/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/engine-world
// L2: Notifier<World, AssemblyPhysicsOn>::raise(event, listener) 005e9740 (explicit instantiation).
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
template void RBX::Notifier<RBX::World, RBX::AssemblyPhysicsOn>::raise(RBX::AssemblyPhysicsOn, RBX::Listener<RBX::World, RBX::AssemblyPhysicsOn>*) const;
