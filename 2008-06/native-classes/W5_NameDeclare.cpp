// native-flags: /O2 /Ob0 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// W5: 005cfe10 is Name::declare<sStarterPackService>() (call_once(callDoDeclare, flag) then tail-jump doDeclare), not Name::mutex (wrong ICF name in the queue).
#include "util/Name.h"
#include "v8datamodel/Hopper.h"
const RBX::Name& w5_declare() { return RBX::Name::declare<RBX::sStarterPackService>(); }
