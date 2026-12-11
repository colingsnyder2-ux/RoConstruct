// =============================================================================
// AutoRecover_0045ba90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0045ba90.cpp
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

#include <string>
#include <stdexcept>
#include <new>
#include <windows.h>
#include <GL/gl.h>

// INFERRED: minimal local G3D declarations; real headers not shown in the prompt.
namespace G3D
{
class GWindow {
public:
    virtual void v00(); // vtable slot layout unknown; slot 0x98/4 used below via setAsCurrent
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

extern "C" void* fn_006a0920(int a1, int a2);

extern G3D::GWindow* g_currentWindow;      // 0x96eff4
extern bool g_renderDeviceCreated;         // 0x972888

// INFERRED: window class with virtual at +0x98 (makeCurrent-like)
struct GWindowV {
    virtual void s0();
};
typedef void (__thiscall *WinFn)(void*);

// INFERRED: owner class layout from offsets a4/ac/88
struct RenderOwner {
    char pad0[0x88];
    bool alphaWrite;
    char pad1[0xa4 - 0x89];
    G3D::GWindow* window;
    char pad2[4];
    G3D::RenderDevice* renderDevice;
};

extern "C" void __fastcall fn_0045ba90(RenderOwner* self, int unusedEdx, G3D::GWindow* window)
{
    self->window = window;
    if (g_currentWindow != window) {
        (*(void (__thiscall **)(void*))(*(char**)window + 0x98))(window);
        g_currentWindow = window;
    }

    if (G3D::GLCaps::renderer() == "GDI Generic") {
        { std::string msg("This computer does not have correctly installed graphics drivers and is using the default Microsoft OpenGL implementation"); throw std::runtime_error(msg); }
    }

    // INFERRED: renderDevice at +0xac is a scoped_ptr-like owner: reset(new) deletes the old one when different
    {
        G3D::RenderDevice* dev = new G3D::RenderDevice();
        G3D::RenderDevice* old = self->renderDevice;
        if (dev != old && old) {
            delete old;
        }
        self->renderDevice = dev;
    }

    if (!self->renderDevice->init(self->window, G3D::Log::common())) {
        delete self->renderDevice;
        self->renderDevice = 0;
        std::string msg("renderDevice->init failed");
        throw std::runtime_error(msg);
    }

    g_renderDeviceCreated = true;
    self->renderDevice->setSwapBuffersAutomatically(false);
    if (self->alphaWrite) {
        self->renderDevice->enableAlphaWrite();
    }
    if (glGetError() != 0) {
        { std::string msg("GL error creating RenderDevice"); throw std::runtime_error(msg); }
    }
}
