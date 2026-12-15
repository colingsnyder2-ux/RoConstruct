// Browser externalization of the recovered translation-unit-local 2008 signal descriptor.
#include "util/RunStateOwner.h"

namespace RBX {
Reflection::SignalDesc<RunService, void(float)> event_Heartbeat("Heartbeat", "step");
}
