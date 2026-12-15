// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// The original defines a static SignalDesc in RunStateOwner.cpp. The earlier version declared a minimal local SignalDesc (empty class: 1 byte)
// whose ctor 0x556960 then constructed the REAL descriptor into it and overflowed the neighbouring data (startup AV when the signal container held
// &event_Heartbeat). Use the real SignalDesc from reflection/signal.h so sizeof matches. Ctor 0x556960, atexit destructor 0x7fc810, object 0x973b40.
#include "v8tree/Instance.h"
#include "reflection/signal.h"

namespace RBX {
extern "C" Reflection::ClassDescriptor& fn_00556430();   // RunService class descriptor accessor (original 00556430; GeneratedUnfold.cpp defines it)
// INFERRED: no native RunService header yet: SignalDesc only needs Class::classDescriptor().
class RunService { public: static Reflection::ClassDescriptor& classDescriptor() { return fn_00556430(); } };
// INFERRED: the object lives at 0x973b40 as a static of type SignalDesc<RunService, void(float)>
static Reflection::SignalDesc<RunService, void(float)> event_Heartbeat("Heartbeat", "interval");
}
