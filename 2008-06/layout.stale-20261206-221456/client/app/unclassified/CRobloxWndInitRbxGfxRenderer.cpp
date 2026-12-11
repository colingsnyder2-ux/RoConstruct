// =============================================================================
// CRobloxWndInitRbxGfxRenderer.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CRobloxWndInitRbxGfxRenderer.cpp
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

// STOPGAP, NOT byte-exact (owner donor-stopgap lane; never census-exact): 0045cbf0 CRobloxWnd::initRbxGfxRenderer (INFERRED name) as a member
#include "CRobloxView.h"
#include "LogManager.h"
#include <new>
#include <string>
#include <stdexcept>
#include <afxwin.h>

// INFERRED: Ogre imports declared locally (VisualEngine2008.h needs OgrePrerequisites.h, not on the include path).
namespace Ogre
{
    class VisualEngine {
    public:
        VisualEngine();
        void initialize(int api, HWND hwnd, int width, int height, int antialiasMode, std::string logFile);
    };
    class ColourValue { public: float r, g, b, a; };   // class, not struct: Ogre exports mangle it as V (ABVColourValue)
    struct StringUtil {
        static __declspec(dllimport) bool match(const std::string& str, const std::string& pattern, bool caseSensitive);
    };
    struct Animation {
        enum InterpolationMode { IM_LINEAR };
        enum RotationInterpolationMode { RIM_LINEAR };
        static __declspec(dllimport) void setDefaultInterpolationMode(InterpolationMode m);
        static __declspec(dllimport) void setDefaultRotationInterpolationMode(RotationInterpolationMode m);
    };
    struct SceneManager { __declspec(dllimport) void setAmbientLight(const ColourValue& c); };
    struct Camera {
        __declspec(dllimport) void setPosition(float x, float y, float z);
        __declspec(dllimport) void lookAt(float x, float y, float z);
    };
}

extern "C" unsigned long fn_00678510(void);                                   // getVideoMemory
extern "C" void* __fastcall fn_006786c0(void* self, int unusedEdx);           // VisualEngine::VisualEngine
extern "C" void* fn_00407be0(void* out);                                      // DebugSettings singleton
extern "C" void* __fastcall fn_005634b0(void* self, int unusedEdx, std::string* ret); // gfxcard()
extern "C" char* fn_00412d50(void);                                           // CRenderSettings singleton
extern "C" int fn_00427b60(void);                                             // G3D::assertionHook
extern "C" int __fastcall fn_00428050(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0067a7e0(void* ve, int unusedEdx, int api, int hwnd, int width, int height, int aa, std::string logFile);
extern "C" void fn_004d71a0(bool value);
extern "C" int __fastcall fn_00449440(void* self, int unusedEdx);
extern "C" int fn_0045b0d0(void);
extern "C" void __fastcall fn_0045ace0(void* self, int unusedEdx);            // G3D::GWindow::Settings ctor

// INFERRED: G3D headers not available; local stand-in for GWindow::Settings (0x60 bytes, width/height first, string at +0x40).
struct LocalWindowSettings {
    int width;
    int height;
    char pad[0x38];
    std::string title;
    int tail;
};

// INFERRED: globals at 0x962f68 (aa tier), 0x962f64, 0x96de64
extern int nativeShadowMode;                 // 00962f68 (the draft called it nativeShadowMode)
extern bool nativeShadowThrottle;            // 00962f64
namespace RBX
{
    extern bool shadowsEnabled;   // 0096de64 (the draft called it RBX::shadowsEnabled)
    extern const char sDebugSettings[];
    class DebugSettings {
    public:
        std::string gfxcard() const;
    };
    template<class T, const char* sName>
    class GlobalSettingsItem {
    public:
        static T& singleton();
    };
}

void CRobloxWnd::initRbxGfxRenderer(int width, int height)
{
    char* base = (char*)this;
    char settingsBuf[sizeof(LocalWindowSettings)];
    fn_0045ace0(settingsBuf, 0);
    LocalWindowSettings& settings = *(LocalWindowSettings*)settingsBuf;
    settings.width = width;
    settings.height = height;

    CClientDC dc(this);
    RECT rc;
    ::GetClientRect(m_hWnd, &rc);

    int videoMemory = (int)fn_00678510();
    void* mem = ::operator new(0x808);
    Ogre::VisualEngine* ve = mem ? new (mem) Ogre::VisualEngine() : 0;
    *(void**)(base + 0xb8) = ve;

    std::string gfx = RBX::GlobalSettingsItem<RBX::DebugSettings, RBX::sDebugSettings>::singleton().gfxcard();

    // INFERRED: tier thresholds from disassembly (100MB, 200MB, 400MB, 800MB)
    int aaFixed = *(int*)(fn_00412d50() + 0x13c);
    int tiers[3] = { 0xbebc200, 0x17d78400, 0x2faf0800 };
    int lowTiers[3] = { 0x5f5e100, 0xbebc200, 0x17d78400 };
    bool low = Ogre::StringUtil::match(gfx, "*Radeon*", false)
            || Ogre::StringUtil::match(gfx, "*ALL-IN-WONDER*", false);
    bool intel = Ogre::StringUtil::match(gfx, "*Intel*", false);
    bool useLow = low || intel;
    int* t = useLow ? lowTiers : tiers;
    bool lowFlag = false;
    if (aaFixed == 0) {
        if (videoMemory < t[0]) { lowFlag = true; nativeShadowMode = 0; }
        else if (videoMemory < t[1]) { lowFlag = true; nativeShadowMode = 1; }
        else if (videoMemory > t[2]) { lowFlag = true; nativeShadowMode = 2; }
    } else {
        lowFlag = aaFixed != 2;
    }
    if (lowFlag != RBX::shadowsEnabled) RBX::shadowsEnabled = lowFlag;
    if (RBX::shadowsEnabled) *(int*)(*(char**)(base + 0xb8) + 0x7f8) = 0;

    int aa = 0;
    switch (*(int*)(fn_00412d50() + 0x138)) {
    case 0: aa = (videoMemory >= 0xbebc200) ? 2 : 0; break;
    case 1: aa = 0; break;
    case 2: aa = 2; break;
    default:
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "Unknown antialiasing mode");
        aa = 2;
        break;
    }

    try {
        ve->initialize(*(int*)(base + 0x5c) != 3, *(HWND*)(base + 0x20),
                       rc.right - rc.left, rc.bottom - rc.top, aa, MainLogManager::getMainLogManger()->MakeLogFileName("gfx"));
        nativeShadowThrottle = *(int*)(fn_00412d50() + 0x140) != 2;

        int hq;
        switch (*(int*)(fn_00412d50() + 0x134)) {
        case 0:
            hq = videoMemory >= 0x5f5e100 && *(char*)(*(char**)(base + 0xb8) + 0x804) != 0;
            break;
        case 1: hq = 1; break;
        default: hq = 0; break;
        }
        fn_004d71a0(hq != 0);
        Ogre::Animation::setDefaultInterpolationMode(Ogre::Animation::IM_LINEAR);
        Ogre::Animation::setDefaultRotationInterpolationMode(Ogre::Animation::RIM_LINEAR);

        Ogre::ColourValue amb = { 0.5f, 0.5f, 0.5f, 1.0f }; // INFERRED: constant at 0x819bac
        (*(Ogre::SceneManager**)(*(char**)(base + 0xb8) + 4))->setAmbientLight(amb);
        (*(Ogre::Camera**)(*(char**)(base + 0xb8) + 8))->setPosition(0.0f, 1.0f, 1.0f);
        (*(Ogre::Camera**)(*(char**)(base + 0xb8) + 8))->lookAt(0.0f, 1.0f, 0.0f);
    }
    catch (std::exception& e) {
        if (*(int*)(base + 0x60) == 0 &&
            fn_00449440(fn_00412d50(), 0) == 1) {
            ++*(int*)(base + 0x60);
            RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR,
                "Direct3D error: \"%s\". Trying OpenGL stable.", e.what());
            *(int*)(base + 0x5c) = 2;
            createRenderer(width, height);
            return;
        }
        fn_0045b0d0();
        throw std::runtime_error(std::string("Graphics failed to initialize"));
    }
}
