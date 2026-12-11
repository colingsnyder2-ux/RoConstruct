// =============================================================================
// RenderDevice__CRobloxWndCreateRenderDeviceV3.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/RenderDevice__CRobloxWndCreateRenderDeviceV3.cpp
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

// 0045ba90 CRobloxWnd::createRenderDevice (INFERRED name; the server unit calls it attach/createRenderDevice).
#include "CRobloxView.h"
#include <stdexcept>
#include <string>
#include <windows.h>
#include <GL/gl.h>
#include <GLG3D/RenderDevice.h>
#include <GLG3D/GLCaps.h>
#include <G3D/Log.h>

extern bool g_renderDeviceCreated;     // 00972888

void CRobloxWnd::createRenderDevice(G3D::GWindow* window)
{
    adorn = window;
    window->makeCurrent();
    if (G3D::GLCaps::renderer() == "GDI Generic")
        throw std::runtime_error("This computer does not have correctly installed graphics drivers and is using the default Microsoft OpenGL implementation. Most graphics capabilities are disabled. To correct this problem, download and install the latest drivers for the graphics card.");

    renderDevice.reset(new G3D::RenderDevice);
    if (!renderDevice->init(adorn, G3D::Log::common())) {
        renderDevice.reset();
        throw std::runtime_error("renderDevice->init failed");
    }
    g_renderDeviceCreated = true;
    renderDevice->setSwapBuffersAutomatically(false);
    if (flags_88_8b[0])
        renderDevice->enableAlphaWrite();
    if (glGetError() != 0)
        throw std::runtime_error("GL error creating RenderDevice");
}
