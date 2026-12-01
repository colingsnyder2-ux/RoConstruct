// 00456400: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/AppUnit454_2008ReportStats.cpp"

// INFERRED: 00456400 is a 5-byte jump to RBX::ServiceProvider::doGetClassIndex<class RBX::Stats::StatsService>; the forwarder name and owner are placeholders.
unsigned int __cdecl sub_00456400() { return RBX::ServiceProvider::doGetClassIndex<class RBX::Stats::StatsService>(); }

#include "CRobloxView.h"

// INFERRED: 0x006a0c68 is a thiscall helper (probably a base-class/MFC function) that is
// tail-called with the same this pointer; its return type is unknown, so void is assumed.
// It is declared with only the object pointer so no edx setup is emitted before the jump.
extern "C" void __fastcall fn_006a0c68(CRobloxWnd* self);

extern "C" void __fastcall fn_0045bf80(CRobloxWnd* self, int unusedEdx)
{
    self->sub_0045beb0();
    fn_006a0c68(self);
}

#include <afxwin.h>
#include <stdexcept>
#include <string>

// INFERRED: callee signatures follow the disassembly. Header types for G3D, RBX and CRenderSettings are not available here, so opaque pointers are used.
struct SettingsBlob { int f[0x1c]; };

extern "C" void __fastcall fn_0045ace0(SettingsBlob* self, int unusedEdx);
extern "C" void* fn_00482b30(SettingsBlob* s, HWND h);
extern "C" int __fastcall fn_0045ba90(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00449440(void* self, int unusedEdx);
extern "C" int __fastcall fn_0045cbf0(void* self, int unusedEdx, int a1, int a2);
extern "C" int fn_0045b0d0(void);
extern "C" void* fn_00412d50(void);
extern "C" void __fastcall fn_00449180(void* self, int unusedEdx, int mode);
extern "C" void* fn_00569620(void* out);
extern "C" void fn_005693a0(void* so, int type, const char* fmt, ...);
extern "C" void* fn_005690f0(void* out);
extern "C" void __fastcall fn_00568910(void* self, int unusedEdx);
extern "C" void __fastcall fn_00600660(void* sp, int unusedEdx);
extern "C" int g_930668;

extern "C" void __fastcall fn_0045d280(CWnd* self, int unusedEdx, int width, int height)
{
    char* me = (char*)self;
    std::string unusedStr;
    SettingsBlob settings;
    fn_0045ace0(&settings, 0);
    settings.f[0] = width;
    settings.f[1] = height;
    settings.f[0x14 / 4] = 0x18;
    settings.f[0x10 / 4] = *(unsigned char*)(me + 0x88) ? 8 : 0;
    settings.f[0x1c / 4 - 0] = 8;
    settings.f[0x20 / 4] = g_930668;

    CClientDC dc(self);
    RECT rc;
    GetClientRect(self->m_hWnd, &rc);
    try {
        void* win = fn_00482b30(&settings, (HWND)dc.m_hDC);
        fn_0045ba90(self, 0, (int)win);
    }
    catch (std::exception& e) {
        if (*(int*)(me + 0x60) == 0 && fn_00449440(fn_00412d50(), 0) == 1) {
            ++*(int*)(me + 0x60);
            char sp[8];
            void* so = *(void**)fn_00569620(sp);
            fn_005693a0(so, 2, "OpenGL-G3D failed: \"%s\". Trying RbxGfx.", e.what());
            fn_00600660(sp, 0);
            *(int*)(me + 0x5c) = 3;
            try {
                fn_0045cbf0(self, 0, width, height);
            }
            catch (...) {
                if (fn_00449440(fn_00412d50(), 0) == 1) {
                    fn_00449180(fn_00412d50(), 0, 3);
                    char gs[8];
                    void* g = *(void**)fn_005690f0(gs);
                    fn_00568910(g, 0);
                    fn_00600660(gs, 0);
                    AfxMessageBox("There has been an error in graphics initialization. ROBLOX has made changes to your settings.", MB_ICONEXCLAMATION, 0);
                    AfxPostQuitMessage(0);
                    fn_0045b0d0();
                    throw;
                }
                fn_0045b0d0();
                throw std::runtime_error(std::string("Graphics failed to initialize"));
            }
        } else {
            fn_0045b0d0();
            throw std::runtime_error(std::string("Graphics failed to initialize"));
        }
    }
}

// INFERRED: no G3D header was reachable, so the G3D types the target uses are
// declared locally. Only the signatures needed for the mangled names to match
// are given.
namespace G3D {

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

#include <GL/gl.h>

extern "C" void* __fastcall fn_0041eea0(void* serviceProvider, int unusedEdx);
extern "C" void __fastcall fn_0045bc80(CRobloxWnd* self, int unusedEdx, int arg);
extern "C" void __fastcall fn_0045e3f0(CRobloxWnd* self, int unusedEdx, int arg);
extern "C" void __fastcall fn_005555e0(void* runService, int unusedEdx, void* runView);

// INFERRED: global ContentProvider pointer at 0x974d74, set only for the duration of the draw
extern void* g_contentProvider_00974d74;

namespace {
// INFERRED: scope guard that restores the re-entrancy flag at 0x89 (saved at [esp+0xc], restored on exit)
struct FlagGuard {
    unsigned char* p;
    unsigned char saved;
    explicit FlagGuard(unsigned char* f) : p(f), saved(*f) { *f = true; }
    ~FlagGuard() { *p = saved; }
};
}

// INFERRED: CRobloxWnd::draw is not declared in CRobloxView.h, so the target is defined
// under the fn_ convention (public members only) until the header gains `void draw(void*);`.
extern "C" void __fastcall fn_0045e6c0(CRobloxWnd* self, int unusedEdx, void* arg)
{
    if (self->flags_88_8b[1])
        return;
    FlagGuard guard(&self->flags_88_8b[1]);

    if (!self->dataModelPtr.get()) {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(0x4100);
    } else if (!self->slot_b0.get()) {
        if (self->slot_78)
            fn_005555e0(self->slot_78.get(), 0, static_cast<RBX::IRunView*>(self));
    } else {
        g_contentProvider_00974d74 = fn_0041eea0(self->dataModelPtr.get(), 0);
        if (self->mode_5c == 2)
            fn_0045bc80(self, 0, (int)arg);
        else
            fn_0045e3f0(self, 0, (int)arg);
        g_contentProvider_00974d74 = 0;
    }
}
