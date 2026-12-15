// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native tail-jump thunks (5 B `jmp`), identity placeholders. Callee identities: 0056fef0 is the reflection class-list
// accessor (function-local static vector, AppUnit5ACScriptContext.cpp rootDescriptor row); 0049edb0 is the Network::Client
// statics initializer (AutoRecover_0049edb0.cpp). Shapes from the byte-exact mined analogs src/2008-06/0056ff50.cpp / 0049f2d0.cpp.
// INFERRED: the wrapper names; the targets are separately compiled out-of-line functions.
#include <vector>
namespace RBX { namespace Reflection { class ClassDescriptor; } }

std::vector<RBX::Reflection::ClassDescriptor*>& __cdecl classDescriptorList_0056fef0();   // 0056fef0
void __cdecl clientStatics_0049edb0();                                                    // 0049edb0

// 0056ff50
std::vector<RBX::Reflection::ClassDescriptor*>& __cdecl sub_0056ff50()
{
    return classDescriptorList_0056fef0();
}

// 0049f2d0
void __cdecl sub_0049f2d0()
{
    clientStatics_0049edb0();
}
