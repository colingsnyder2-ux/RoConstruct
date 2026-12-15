// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// 0057b570: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "reflection/reflection.h"
#include "reflection/signal.h"
#include "v8tree/Instance.h"

template void RBX::Reflection::SignalDescImpl<2, void __cdecl(boost::shared_ptr<RBX::Instance>, int)>::fire(RBX::Reflection::SignalSource*, boost::shared_ptr<RBX::Instance>, int);
