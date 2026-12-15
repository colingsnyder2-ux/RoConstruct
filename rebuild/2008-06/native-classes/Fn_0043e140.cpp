// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-string
// 0043e140 ScriptItem::OnInplaceButtonDown hand-written unit (needs /D_AFXDLL); body = PropGridScriptItemInplace.cpp
// EXACT (near2, 2026-12-06): outer-loop `it++` (post-increment) fixed the esi/edi reload order that parked it at 99.34%.
// Rejected: end-before-begin, groupEnd after classes end, inner end hoisted (all worse); `groups` reference + `!= groupEnd` fixed the first swap.
// 2008-06 ScriptItem::OnInplaceButtonDown 0043e140 (603 B). Body from the guarded draft in PropertyGridItems2008.cpp.
// INFERRED: 0044ae00 is a CRobloxApp member (thiscall on AfxGetApp(), ret 8, one shared_ptr<Script> by value); CRobloxApp.h
// does not declare it, so a local stand-in class supplies the declaration (name openScript provisional).
#include "PropertyGridItems2008.h"
#include "script/Script.h"
class CRobloxAppOpenScript : public CWinApp {
public:
    void openScript(boost::shared_ptr<RBX::Script> script);   // 0044ae00
};
void ScriptItem::OnInplaceButtonDown(CXTPPropertyGridInplaceButton*)
{
    const RBX::SelectionGroup::iterator groupEnd = grid->groups.end();
    for (std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator it = classes.begin(), end = classes.end(); it != end; it++) {
        const RBX::Reflection::ClassDescriptor* descriptor = *it;
        RBX::SelectionGroup& groups = grid->groups;
        RBX::SelectionGroup::iterator instances = groups.find(descriptor);
        if (instances != groupEnd) {
            for (std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator i = instances->second.begin(), iend = instances->second.end(); i != iend; ++i)
                if (RBX::Script* script = dynamic_cast<RBX::Script*>(i->get()))
                    static_cast<CRobloxAppOpenScript*>(AfxGetApp())->openScript(RBX::shared_from(script));
        }
    }
}
