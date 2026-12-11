// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// RunService::event_Heartbeat as the exported class static (raiseHeartbeat 004d0840 / 00554960 references
// ?event_Heartbeat@RunService@RBX@@2V?$SignalDesc@VRunService@RBX@@$$A6AXM@Z@Reflection@2@A). The original defines it in
// RunStateOwner.cpp (object 00973b40, ctor 00556960, initializer 007f2830); AutoRecover_007f2830.cpp only has a file-local
// copy of that initializer, which nothing can link to. Same minimal local RunService class as that file; the static member
// is what gives the symbol its RunService-scoped mangling. NOTE: remove the file-local copies (R2/UnclassifiedMiscCB/004908a0)
// from the link, otherwise Heartbeat is registered more than once.
#include "v8tree/Instance.h"
#include "reflection/signal.h"

namespace RBX {
extern "C" Reflection::ClassDescriptor& fn_00556430();   // RunService class descriptor accessor (00556430)
// INFERRED: no native RunService header here: SignalDesc only needs Class::classDescriptor().
class RunService
{
public:
	static Reflection::ClassDescriptor& classDescriptor() { return fn_00556430(); }
	static Reflection::SignalDesc<RunService, void(float)> event_Heartbeat;
};
Reflection::SignalDesc<RunService, void(float)> RunService::event_Heartbeat("Heartbeat", "interval");
}
