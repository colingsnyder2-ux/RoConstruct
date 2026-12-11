// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <new>
#include "v8tree/Instance.h"

// INFERRED: Unverified draft. The supplied analog is empty, and this
// constructor call previously matched only 39.1%; byte-exact recovery
// cannot be established from the supplied evidence.
extern "C" RBX::Reflection::BoundProp<bool, 1>* __fastcall fn_005ad2b0(
    RBX::Reflection::BoundProp<bool, 1>* self,
    int unusedEdx,
    const char* name,
    const char* category,
    bool RBX::Instance::*member,
    void (RBX::Instance::*changed)(const RBX::Reflection::PropertyDescriptor&),
    RBX::Reflection::PropertyDescriptor::Functionality flags)
{
    return new (self) RBX::Reflection::BoundProp<bool, 1>(
        name, category, member, changed, flags);
}
