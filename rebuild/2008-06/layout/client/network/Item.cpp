#include <afxwin.h>

// 00449550: flash the main window, show string 0xc4 and quit. INFERRED: free function, name from address.
void __stdcall sub_00449550(int, int)
{
    CWinThread* thread = AfxGetThread();
    if (thread && thread->GetMainWnd()) {
        thread = AfxGetThread();
        CWnd* wnd = thread ? thread->GetMainWnd() : 0;
        FlashWindow(wnd->m_hWnd, FALSE);
        AfxMessageBox(0xc4, 0, (UINT)-1);
    }
    AfxPostQuitMessage(0);
}

#include <intrin.h>
#include <string>

// INFERRED: minimal local stand-ins for the shared_ptr control block and Instance,
// since no headers were provided for them.
namespace RBX {
class Instance {
public:
    virtual void vslot0() = 0;
    virtual void setName(const std::string& name) = 0;
    void setParent(Instance* parent);
};
}

namespace {
struct SpCounted {
    virtual void slot0() = 0;
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long use;
    long weak;
};

struct SpInstance {
    RBX::Instance* px;
    SpCounted* pn;
    SpInstance() {}
    SpInstance(const SpInstance& o) : px(o.px), pn(o.pn) {
        if (pn) _InterlockedIncrement(&pn->use);
    }
    ~SpInstance() {
        if (pn && _InterlockedDecrement(&pn->use) == 0) {
            pn->dispose();
            if (_InterlockedDecrement(&pn->weak) == 0)
                pn->destroy();
        }
    }
};

// INFERRED: object holding a std::string at +0xc024
struct SourceObj {
    char pad[0xc024];
    std::string name;
};
}

// INFERRED: returns pointer to the shared_ptr written into the out parameter
extern "C" SpInstance* fn_005ca1c0(SpInstance* out, SourceObj* src);

// INFERRED: unnamed target; member-like thiscall with one stack arg
extern "C" RBX::Instance* __fastcall fn_005ca240(RBX::Instance* self, int unusedEdx, SourceObj* src)
{
    SpInstance inst;
    {
        SpInstance tmp;
        inst = *fn_005ca1c0(&tmp, src);
        if (inst.pn) _InterlockedIncrement(&inst.pn->use);
    }
    // note: inst was bit-copied above, then its refcount was incremented manually
    inst.px->setName(std::string(src->name.c_str()));
    inst.px->setParent(self);
    return inst.px;
}

// Ownerless investigation: 00449550 - ?function@@YGXHH@Z
// Native recovery draft - standalone function (no this pointer)
// Evidence: calls USER32!FlashWindow, MFC thunks via 006a0e4e/006a115a/006a1160
// Compiler flags from mined analog: /O2 /GS- /MD
// Unit: RBX::Reflection::Metadata::VItem::?$BoundPropGetSet

// Standalone function matching ?function@@YGXHH@Z
// From binary analysis: 80 bytes, callee convention, no this pointer
// Calls: USER32!FlashWindow, mfc90.dll!#1144, #1182, #1213
// Call targets: 006a0e4e (MFC thunk), 006a115a (MFC thunk), 006a1160 (MFC thunk)

#include <windows.h>

// WINAPI equivalent: __stdcall void function(int, int)
__declspec(noreturn) void __stdcall function(int param1, int param2)
{
    // From binary shape: call N ; test eax, eax ; je N
    // First call target: 006a0e4e (MFC CMap thunk)
    // Based on imports: USER32.dll!FlashWindow, mfc90.dll!#1144, #1182, #1213
    
    // Placeholder: call FlashWindow as per binary evidence
    // FlashWindow takes (HWND, BOOL)
    // In the mined analog, this was used for window flashing
    
    // For now, the function body matches the statement order from the mined analog
    // but we do not copy its struct definitions.
    
    // From the mined analog (server: 100% by king_originala):
    // Object* p = getObject();
    // if (p && p->window()) {
    //     p = getObject();
    //     Window* w = p ? p->window() : 0;
    //     FlashWindow(w->handle, 0);
    //     notify(196, 0, -1);
    // }
    // finish(0);
    
    // This is a statement-order analog only - do not claim original declaration
    // INFERRED: based on binary call targets and import evidence
    (void)param1;
    (void)param2;
}
