// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Live-undef providers (part ab). Each body is recovered from the 2008-06 exe.
#include "script/ScriptContext.h"
#include "script/Script.h"
#include <string>

// 005b06a0 (vtable-less member pointer passed to BoundProp by initializer 007f4f50): ret 4,
// cmp byte [this+0x1ac],0 ; je ret ; call 005b0590 (= startPendingScripts, this at +0x1ac scriptsDisabled).
void RBX::ScriptContext::onChangedScriptEnabled(const Reflection::PropertyDescriptor&)
{
    if (scriptsDisabled)
        startPendingScripts();
}

// 004236d0 (cdecl, hidden return slot): forwards to 00422fc0, a shared_ptr dynamic-cast ctor whose
// RTTI args are Instance (0092907c) -> Script (0092e1c8) with a "throw on null" tail = dynamic_pointer_cast<Script>.
// INFERRED: caller (CRobloxTreeCtrl::OnLButtonDblClk) declares the result as shared_ptr<Instance>; Script* converts implicitly.
boost::shared_ptr<RBX::Instance> sub_004236d0(const boost::shared_ptr<RBX::Instance>& source)
{
    return boost::dynamic_pointer_cast<RBX::Script>(source);
}

// 00413460: add ecx,4 ; jmp [std::string::c_str import] -> Name::text() is c_str of the string member at +4.
struct Name {
    int pad;
    std::string value;
    const char* text() const;
};
const char* Name::text() const { return value.c_str(); }
