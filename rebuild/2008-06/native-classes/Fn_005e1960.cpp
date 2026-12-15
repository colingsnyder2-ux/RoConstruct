// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 005e1960 hand-written: RBX::Reflection::BoundFuncDesc<Lighting, void(double), 1>::execute instantiation (template mode).
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/Sky.h"
#include "util/RunStateOwner.h"

template void RBX::Reflection::BoundFuncDesc<RBX::Lighting, void(double), 1>::execute(RBX::Reflection::DescribedBase*, RBX::Reflection::FunctionDescriptor::Arguments&) const;
