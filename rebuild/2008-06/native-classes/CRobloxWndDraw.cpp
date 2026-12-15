// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "CRobloxView.h"
#include "v8datamodel/DataModel.h"
#include <GL/gl.h>

// 00974d74: global ContentProvider pointer (defined in GuiContentProviderState.cpp), set for the duration of draw
namespace RBX { extern ContentProvider* guiContentProvider; }

namespace {
// INFERRED: scope guard that restores the re-entrancy flag at 0x89 (saved at [esp+0xc], restored on exit)
struct FlagGuard {
    unsigned char* p;
    unsigned char saved;
    explicit FlagGuard(unsigned char* f) : p(f), saved(*f) { *f = true; }
    ~FlagGuard() { *p = saved; }
};
}

// 0045e6c0
void CRobloxWnd::draw(int arg)
{
    if (f89)
        return;
    FlagGuard guard(&f89);

    if (!dataModelPtr.get()) {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(0x4100);
    } else if (!slot_b0.get()) {
        if (slot_78.get())
            slot_78->runViewValid(static_cast<RBX::IRunView*>(this));
    } else {
        RBX::guiContentProvider = dataModelPtr->getContentProvider();
        if (mode_5c == 2)
            render(arg);
        else
            doRender(arg);
        RBX::guiContentProvider = 0;
    }
}
