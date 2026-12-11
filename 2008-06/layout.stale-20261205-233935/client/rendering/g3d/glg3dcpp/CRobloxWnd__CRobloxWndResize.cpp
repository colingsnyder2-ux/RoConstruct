// =============================================================================
// CRobloxWnd__CRobloxWndResize.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/CRobloxWnd__CRobloxWndResize.cpp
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
#include "GLG3D/GWindow.h"
#include "GLG3D/RenderDevice.h"
#include "GLG3D/glcalls.h"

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
    flags_88_8b[3] = true;
}
