// STOPGAP: CRobloxWnd::createRenderDevice (fn_0045ba90) with defined state globals (fixes cmp [0], edi crash)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <string>
#include <stdexcept>
#include <new>
#include <windows.h>
#include <GL/gl.h>

namespace G3D {
class GWindow {
public:
    virtual void v00();
};
class Log {
public:
    static Log* common();
};
class GLCaps {
public:
    static const std::string& renderer();
};
class RenderDevice {
public:
    char data[0x8b0];
    RenderDevice();
    ~RenderDevice();
    bool init(GWindow* window, Log* log);
    void setSwapBuffersAutomatically(bool b);
    void enableAlphaWrite();
};
}

static G3D::GWindow* g_currentWindow_0045ba90 = 0;
static bool g_renderDeviceCreated_0045ba90 = false;

struct RenderOwner_0045ba90 {
    char pad0[0x88];
    bool alphaWrite;
    char pad1[0xa4 - 0x89];
    G3D::GWindow* window;
    char pad2[4];
    G3D::RenderDevice* renderDevice;
};

extern "C" void __fastcall fn_0045ba90(RenderOwner_0045ba90* self, int unusedEdx, G3D::GWindow* window)
{
    self->window = window;
    if (g_currentWindow_0045ba90 != window) {
        (*(void (__thiscall **)(void*))(*(char**)window + 0x98))(window);
        g_currentWindow_0045ba90 = window;
    }
    if (G3D::GLCaps::renderer() == "GDI Generic") {
        std::string msg("This computer does not have correctly installed graphics drivers and is using the default Microsoft OpenGL implementation");
        throw std::runtime_error(msg);
    }
    {
        G3D::RenderDevice* dev = new G3D::RenderDevice();
        G3D::RenderDevice* old = self->renderDevice;
        if (dev != old && old)
            delete old;
        self->renderDevice = dev;
    }
    if (!self->renderDevice->init(self->window, G3D::Log::common())) {
        delete self->renderDevice;
        self->renderDevice = 0;
        std::string msg("renderDevice->init failed");
        throw std::runtime_error(msg);
    }
    g_renderDeviceCreated_0045ba90 = true;
    self->renderDevice->setSwapBuffersAutomatically(false);
    if (self->alphaWrite)
        self->renderDevice->enableAlphaWrite();
    if (glGetError() != 0) {
        std::string msg("GL error creating RenderDevice");
        throw std::runtime_error(msg);
    }
}
