// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <GLG3D/GWindow.h>
#include "CRobloxView.h"
#include "LogManager.h"
#include <new>
#include <string>
#include <stdexcept>
#include <afxwin.h>
#include "v8datamodel/DataModel.h"
#include "GLG3D/RenderDevice.h"
#include "util/RunStateOwner.h"
#include <G3D/Stopwatch.h>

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
extern "C" char* fn_00412d50(void);                                           // CRenderSettings singleton
extern "C" void fn_004d71a0(bool value);
extern "C" int __fastcall fn_00449440(void* self, int unusedEdx);
extern "C" int fn_0045b0d0(void);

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
    ::new (settingsBuf) G3D::GWindow::Settings;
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

struct StandardOutOpaque;   // INFERRED: StandardOut singleton 00569620 (cdecl, hidden slot), print 00416e10
extern "C" boost::shared_ptr<StandardOutOpaque>* fn_00569620(boost::shared_ptr<StandardOutOpaque>* out);
extern "C" void __fastcall fn_00416e10(StandardOutOpaque* self, int unusedEdx, int type, const std::exception& e);
struct RunRenderer_b0 {   // INFERRED: slot_b0 vtable +4 takes the RenderDevice and +0x1c returns the Stopwatch
	virtual void v0(); virtual void v1(G3D::RenderDevice*); virtual void v2(); virtual void v3();
	virtual void v4(); virtual void v5(); virtual G3D::Stopwatch* getStopwatch0(); virtual G3D::Stopwatch* getStopwatch();
};
class StopwatchScope {   // INFERRED: scope object of one Stopwatch pointer: ctor ticks, dtor tocks (EH state 2 in 0045bc80)
	G3D::Stopwatch* watch;
public:
	explicit StopwatchScope(G3D::Stopwatch* w) : watch(w) { watch->tick(); }
	~StopwatchScope() { watch->tock(); }
};
struct Fn0045fd80Owned { virtual ~Fn0045fd80Owned() {} };   // INFERRED: +0xb4/+0xb8 owners have a virtual deleting destructor (slot 0)

LRESULT CRobloxWnd::OnMessage4bb(WPARAM, LPARAM)
{
	SetFocus();
	return 0;
}

void CRobloxWnd::OnDestroy()
{
	swapBuffers();
	setDataModel(0);
	if (mode_5c == 2) {
		shutdownGraphics();
		CWnd::OnDestroy();
		return;
	}
	if (visualEngine) {
		Fn0045fd80Owned* a = reinterpret_cast<Fn0045fd80Owned*>(slot_b4.get());
		if (a)
			delete a;
		*reinterpret_cast<void* volatile*>(&slot_b4) = 0;   // INFERRED: auto_ptr word cleared after the virtual deleting destructor call
		delete (Fn0045fd80Owned*)visualEngine;
	}
	CWnd::OnDestroy();
}

void CRobloxWnd::render(bool render2d)   // scratch CRobloxView.h declares render(bool): 0045bc80 tests the argument as a byte
{
	renderDevice->pushState();
	try {
		RBX::DataModel::Lock lock(dataModelPtr);
		reinterpret_cast<RunRenderer_b0*>(slot_b0.get())->v1(renderDevice.get());
		StopwatchScope sw(reinterpret_cast<RunRenderer_b0*>(slot_b0.get())->getStopwatch());
		dataModelPtr->renderPass3dAdorn(slot_b4.get());
		if (render2d) {
			renderDevice->push2D();
			dataModelPtr->renderPass2d(slot_b4.get(), static_cast<RBX::IMetric*>(this));
			renderDevice->popState();
		}
	} catch (std::exception& e) {
		boost::shared_ptr<StandardOutOpaque> so;
		fn_00569620(&so);
		fn_00416e10(so.get(), 0, 3, e);
	}
	if (slot_78)
		slot_78->runViewValid(this);
	renderDevice->popState();
}
