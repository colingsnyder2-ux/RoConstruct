// =============================================================================
// CRobloxWnd__CRobloxWndPaint.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/CRobloxWnd__CRobloxWndPaint.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CRobloxView.h"
#include "v8datamodel/DataModel.h"

// INFERRED: minimal member-call shims for callees whose real classes are not recovered; each is a plain thiscall at the address given.
struct RbxGWindowOps { void makeCurrent(); };            // 0045ad50
struct RbxRenderDeviceOps { void beginFrame(); void endFrame(); };   // 0047ce40 / 0047cea0
struct RbxDataModelOps { bool unknown575820(); };        // 00575820
struct ProfilerMark {                                     // 005c3f80 ctor, 005c42d0 dtor (24-byte stack object)
    char data[24]; // INFERRED: 24 bytes from the frame layout (rc RECT overlays it in the other branch)
    ProfilerMark(void* profiler, bool enable);
    ~ProfilerMark();
};
void fn_00548cb0();                                       // RenderBaseMesh::makeVAR
char* fn_00412d50();                                      // GlobalSettingsItem<CRenderSettings>::singleton
// INFERRED: unknown global object with a vtable; slot 2 takes one pointer and returns bool.
struct UnkIface {
    virtual void slot0();
    virtual void slot1();
    virtual char slot2(void* arg);
};
extern UnkIface* g_0096d510;
extern char g_009738a1;

bool CRobloxWnd::tryPaint()
{
    bool drawn = false;
    CPaintDC dc(this);

    if (adorn && dc.m_hDC && dataModelPtr.get() && !::IsRectEmpty(&dc.m_ps.rcPaint))
    {
        reinterpret_cast<RbxGWindowOps*>(adorn)->makeCurrent();
        if (renderDevice.get() == 0) {
            RECT rc;
            ::GetClientRect(m_hWnd, &rc);
            ::DrawTextA(dc.m_hDC, "Roblox can't run with your graphics driver", -1, &rc, 0x8000);
        } else {
            void* prof = source_98.get(); ProfilerMark mark(prof, true);
            sub_0045beb0();
            reinterpret_cast<RbxRenderDeviceOps*>(renderDevice.get())->beginFrame();
            draw(1);
            drawn = true;
            reinterpret_cast<RbxRenderDeviceOps*>(renderDevice.get())->endFrame();
            flags_88_8b[2] = true;
            if (flags_88_8b[3] == 0) {
                char* s = fn_00412d50();
                void* arg = s ? s + 0x14 : 0;
                // STOPGAP: guard g_0096d510 (OneBuildDataZero=0) against WM_PAINT 0xC000041D null deref
                if (!g_0096d510 || !g_0096d510->slot2(arg) || !reinterpret_cast<RbxDataModelOps*>(dataModelPtr.get())->unknown575820()) {
                    sub_0045beb0();
                    flags_88_8b[3] = false;
                }
            } else {
                sub_0045beb0();
                flags_88_8b[3] = false;
            }
            if (flag_80) {
                flag_80 = false;
                fn_00548cb0();
                g_009738a1 = 1;
            }
        }
    }
    return drawn;
}

// INFERRED: the object at this+0xb8 holds a pointer (at +0xc) to an object whose vtable slots 3 and 4 return the
// surface width and height (draft evidence: AutoRecover_0045e7a0 byte-compared 52% before this rewrite).
struct RbxSurfaceInner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int getWidth();
    virtual int getHeight();
};
struct RbxSurfaceHolder {
    char pad[0xc];
    RbxSurfaceInner* inner;
};
extern bool g_skipPaintCheck_0096df64;

bool CRobloxWnd::repaintIfResized()
{
    if (!g_skipPaintCheck_0096df64) {
        bool needInvalidate = false;
        {
            CPaintDC dc(this);
            int left = dc.m_ps.rcPaint.left;
            int top = dc.m_ps.rcPaint.top;
            int right = dc.m_ps.rcPaint.right;
            int bottom = dc.m_ps.rcPaint.bottom;
            if (right != 0 || left != 0 || top != 0 || bottom != 0) {
                if ((right - left + 1) < reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getWidth() ||
                    (bottom - top + 1) < reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getHeight())
                {
                    reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getWidth();
                    reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getHeight();
                    needInvalidate = true;
                }
            }
        }
        if (needInvalidate) {
            CWnd* top = this;
            CWnd* p = CWnd::FromHandle(::GetParent(top->m_hWnd));
            while (p) {
                top = p;
                p = CWnd::FromHandle(::GetParent(top->m_hWnd));
            }
            ::InvalidateRgn(top->m_hWnd, NULL, FALSE);
            g_skipPaintCheck_0096df64 = true;
            return false;
        }
    } else {
        g_skipPaintCheck_0096df64 = false;
    }
    draw(1);
    return true;
}

void CRobloxWnd::OnPaint()
{
    bool handled;
    if (mode_5c == 2)
        handled = tryPaint();
    else
        handled = repaintIfResized();

    if (!handled && slot_78.get())
        slot_78->runViewValid(static_cast<RBX::IRunView*>(this));
}
