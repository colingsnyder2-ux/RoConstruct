// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// STOPGAP, NOT byte-exact (owner donor-stopgap lane; never census-exact): 0045d280 CRobloxWnd::initG3DRenderer (INFERRED name), member form of
// the AutoRecover_0045d280 draft (callee fn_ stand-ins resolve by address). Behaviour from the draft, unverified against the exe bytes (548 B vs 563 B).
#include "CRobloxView.h"
#include <stdexcept>
#include <string>

// 0045d280 CRobloxWnd::initG3DRenderer (INFERRED name); member form of the fn_0045d280 draft. INFERRED: callee signatures follow the disassembly. Header types for G3D, RBX and CRenderSettings are not available here, so opaque pointers are used.
struct SettingsBlob { int f[0x17]; };

extern "C" void __fastcall fn_0045ace0(SettingsBlob* self, int unusedEdx);
extern "C" void* fn_00482b30(SettingsBlob* s, HWND h);
extern "C" int __fastcall fn_0045ba90(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00449440(void* self, int unusedEdx);
extern "C" int fn_0045b0d0(void);
extern "C" void* fn_00412d50(void);
extern "C" void __fastcall fn_00449180(void* self, int unusedEdx, int mode);
extern "C" void* fn_00569620(void* out);
extern "C" void fn_005693a0(void* so, int type, const char* fmt, ...);
extern "C" void* fn_005690f0(void* out);
extern "C" void __fastcall fn_00568910(void* self, int unusedEdx);
extern "C" void __fastcall fn_00600660(void* sp, int unusedEdx);
#include "CRenderSettings.h"   // CRenderSettings::aaSamples 00930668

void CRobloxWnd::initG3DRenderer(int width, int height)
{
    SettingsBlob settings;
    fn_0045ace0(&settings, 0);
    settings.f[0] = width;
    settings.f[1] = height;
    settings.f[5] = 8;
    settings.f[6] = wantAlpha ? 8 : 0;
    settings.f[7] = 0x18;
    settings.f[8] = 8;
    settings.f[9] = (int)CRenderSettings::aaSamples;

    CClientDC dc(this);
    RECT rc;
    ::GetClientRect(m_hWnd, &rc);
    try {
        void* win = fn_00482b30(&settings, (HWND)dc.m_hDC);
        fn_0045ba90(this, 0, (int)win);
    }
    catch (std::exception& e) {
        if (rendererRetries == 0 && fn_00449440(fn_00412d50(), 0) == 1) {
            ++rendererRetries;
            char sp[8];
            void* so = *(void**)fn_00569620(sp);
            fn_005693a0(so, 2, "OpenGL-G3D failed: \"%s\". Trying RbxGfx.", e.what());
            fn_00600660(sp, 0);
            graphicsMode = 3;
            try {
                initRbxGfxRenderer(width, height);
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
