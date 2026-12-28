// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/V3
// 0045ba90 CRobloxWnd::createRenderDevice (INFERRED name; the server unit calls it attach/createRenderDevice).
// Makes the window current, rejects the "GDI Generic" renderer, creates + inits the G3D RenderDevice (auto_ptr reset
// at +0xac), flags beginImmediately (+0x88) -> enableAlphaWrite (0045ae70), checks glGetError.
// Exact (strings from the exe rdata); scratch header _scratch_V3 adds the member declaration.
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
    if (wantAlpha)
        renderDevice->enableAlphaWrite();
    if (glGetError() != 0)
        throw std::runtime_error("GL error creating RenderDevice");
}
