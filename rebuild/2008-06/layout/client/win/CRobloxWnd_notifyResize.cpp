// =============================================================================
// CRobloxWnd_notifyResize.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/CRobloxWnd_notifyResize.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CRobloxView.h"
#include <string>

// INFERRED: no G3D header was reachable, so the G3D types the target uses are
// declared locally. Only the signatures needed for the mangled names to match
// are given.
namespace G3D
{

class Rect2D {
public:
    float x0, y0, x1, y1;
    static Rect2D xywh(float x, float y, float w, float h);
};

class RenderDevice {
public:
    void notifyResize(int w, int h);
    int height() const;
    int width() const;
    void setViewport(const Rect2D& r);
};

class GLCaps {
public:
    static const std::string& renderer();
};

bool beginsWith(const std::string& test, const std::string& pattern);

}

// INFERRED: global holding the currently-activated object (0x96eff4).
extern void* g_currentActive;

// INFERRED: CRobloxWnd members are reached by raw offsets because no class
// header excerpt was available.
#define WND_FIELD(self, off, T) (*(T*)((char*)(self) + (off)))

extern "C" void __fastcall fn_0045d650(CRobloxWnd* self, int unusedEdx, int arg1, int width, int height)
{
    void* engine = WND_FIELD(self, 0xa4, void*);
    G3D::RenderDevice* rd = WND_FIELD(self, 0xac, G3D::RenderDevice*);
    if (engine == 0 || rd == 0)
        return;

    std::string renderer(G3D::GLCaps::renderer());
    bool isRadeon7500 = G3D::beginsWith(renderer, std::string("MOBILITY RADEON 7500"));

    if (isRadeon7500) {
        self->releaseRenderer();
        self->createRenderer(width, height);

        void* eng = WND_FIELD(self, 0xa4, void*);
        if (g_currentActive != eng) {
            // INFERRED: virtual slot 0x98/4 is an "activate" style method
            typedef void (__thiscall *VFn)(void*);
            VFn fn = (VFn)(*(void***)eng)[0x98 / 4];
            fn(eng);
            g_currentActive = eng;
        }
    } else {
        WND_FIELD(self, 0xac, G3D::RenderDevice*)->notifyResize(width, height);
        G3D::RenderDevice* dev = WND_FIELD(self, 0xac, G3D::RenderDevice*);
        float h = (float)dev->height();
        float w = (float)dev->width();
        G3D::Rect2D r = G3D::Rect2D::xywh(0.0f, 0.0f, w, h);
        WND_FIELD(self, 0xac, G3D::RenderDevice*)->setViewport(r);
    }

    WND_FIELD(self, 0x8b, unsigned char) = 1;
}
