// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/mfc-noinline-pcxstr /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// CRobloxWnd WM_SIZE path (0045d7c0 -> 0045d650 in G3D mode, 0045b010 otherwise). Layout: native-headers/CRobloxView.h.
#include "CRobloxView.h"
#include "GLG3D/GWindow.h"
#include "GLG3D/RenderDevice.h"
#include "GLG3D/glcalls.h"

// 0045d7c0 (WM_SIZE, AfxSig_vwii): sane sizes only (1..0x2000), CWnd::OnSize through Default, then the mode-specific resize.
void CRobloxWnd::OnSizeMessage(UINT type, int cx, int cy)
{
    if (cx > 0 && cy > 0 && cx <= 0x2000 && cy <= 0x2000) {
        Default();
        if (mode_5c == 2)
            resizeG3D(type, cx, cy);
        else
            OnSize(type, cx, cy);
    }
}

// INFERRED: global holding the currently activated GWindow (0x96eff4)
extern G3D::GWindow* g_currentWindow_0096eff4;

// 0045d650 PARKED at 96.3% (354 = 354 B): only instruction scheduling differs (notifyResize arg regs, `mov ecx,[esi+0xac]` before `add esp,0x14`). Rejected: cached dev for notifyResize (83%), temp Rect2D (push eax), float locals.
void CRobloxWnd::resizeG3D(UINT, int width, int height)
{
    if (adorn == 0 || renderDevice.get() == 0)
        return;

    std::string renderer(G3D::GLCaps::renderer());
    bool isRadeon7500;
    {
        std::string pattern("MOBILITY RADEON 7500");
        isRadeon7500 = G3D::beginsWith(renderer, pattern);
    }

    if (isRadeon7500) {
        releaseRenderer();
        try {
            createRenderer(width, height); // INFERRED: catch(...) swallows a failure to recreate (target has an empty catch funclet)
            G3D::GWindow* eng = adorn;
            if (g_currentWindow_0096eff4 != eng) {
                // INFERRED: vtable slot 0x98 of the window (0045d650 loads it directly; the G3D header's makeCurrent is not virtual)
                typedef void (__thiscall *VirtualWindowFn)(G3D::GWindow*);
                reinterpret_cast<VirtualWindowFn*>(*reinterpret_cast<void***>(eng))[0x98 / 4](eng);
                g_currentWindow_0096eff4 = eng;
            }
        } catch (...) {
        }
    } else {
        renderDevice->notifyResize(width, height);
        G3D::RenderDevice* dev = renderDevice.get();
        G3D::Rect2D r = G3D::Rect2D::xywh(0.0f, 0.0f, (float)dev->width(), (float)dev->height());
        renderDevice->setViewport(r);
    }
    f8b = true;
}
