// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/part-embedded
// 2008-06 v8datamodel/PartInstance.cpp reflection statics (inactive): dynamic initializers 007f44b0 "BreakJoints"
// (PartInstance::destroyJoints 00598c70, descriptor 00976208) and 007f44f0 "MakeJoints" (PartInstance::join 00598c90,
// descriptor 00976060), each BoundFuncDesc<PartInstance, void(), 0> constructor 0059cee0 plus the atexit destructor.
// Same shape as the ModelInstance pair in AppUnit57C_2008ModelInstance.cpp.
#include "v8datamodel/PartInstance.h"
#include "reflection/reflection.h"

namespace RBX
{
	static Reflection::BoundFuncDesc<PartInstance, void(), 0> desc_breakJoints(&PartInstance::destroyJoints, "BreakJoints", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<PartInstance, void(), 0> desc_makeJoints(&PartInstance::join, "MakeJoints", Reflection::FunctionDescriptor::NeedTrustedCaller);
}
