// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// L2: explicit instantiations of the two-argument Notifier::raise(event, listener) members of 005545d0 (RunService/Stepped)
// and 005e9740 (World/AssemblyPhysicsOn).
#include "AppUnit5F0_2008/RealTime2008.h"
#include "util/RunStateOwner.h"
template void RBX::Notifier<RBX::RunService, RBX::Stepped>::raise(RBX::Stepped, RBX::Listener<RBX::RunService, RBX::Stepped>*) const;
