// 005ac1e0: explicit instantiation of the class the body at 005ac1e0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <G3D/Color3.h>
#include "lua/LuaBridge.h"
#include <g3d/color3.h>
#include "reflection/reflection.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"
#include <boost/any.hpp>

template class RBX::Lua::Bridge<G3D::Color3, true>;
template bool RBX::Lua::Bridge<G3D::Color3, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template bool RBX::Lua::Bridge<G3D::Color3, true>::getValue<boost::any>(lua_State*, size_t, boost::any&);
template bool RBX::Lua::Bridge<G3D::Color3, true>::getValue<G3D::Color3>(lua_State*, size_t, G3D::Color3&);

// 005ac560: explicit instantiation of the class the body at 005ac560 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"

template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>::getValue<boost::any>(lua_State*, size_t, boost::any&);
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>::getValue<boost::shared_ptr<RBX::Reflection::DescribedBase>>(lua_State*, size_t, boost::shared_ptr<RBX::Reflection::DescribedBase>&);
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>;
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>::getPtr<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>::getPtr<boost::any>(lua_State*, size_t, boost::any&);
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>::getPtr<boost::shared_ptr<RBX::Reflection::DescribedBase>>(lua_State*, size_t, boost::shared_ptr<RBX::Reflection::DescribedBase>&);

#include "CRobloxView.h"
#include "LogManager.h"
#include <string>
#include <stdexcept>
#include <afxwin.h>

// INFERRED: Ogre imports declared locally (VisualEngine2008.h needs OgrePrerequisites.h, not on the include path).
namespace Ogre {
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
extern "C" void* fn_006a0920(int a1);                                         // operator new
extern "C" void* fn_00407be0(void* out);                                      // DebugSettings singleton
extern "C" void* __fastcall fn_005634b0(void* self, int unusedEdx, std::string* ret); // gfxcard()
extern "C" char* fn_00412d50(void);                                           // CRenderSettings singleton
extern "C" int fn_00427b60(void);                                             // G3D::assertionHook
extern "C" int __fastcall fn_00428050(void* self, int unusedEdx, int a1, int a2);
// 0067a7e0 is the native Ogre::VisualEngine::initialize(int api, HWND, int width, int height, int aa, std::string logFile)
// (thiscall ret 0x30); this fastcall declaration has the same stack layout and is aliased to it in the donor-free link.
extern "C" int __fastcall fn_0067a7e0(void* ve, int unusedEdx, int api, int hwnd, int width, int height, int aa, std::string logFile);
extern "C" void fn_004d71a0(bool value);
extern "C" int __fastcall fn_00449440(void* self, int unusedEdx);
extern "C" int fn_0045b0d0(void);
extern "C" void __fastcall fn_0045ace0(void* self, int unusedEdx);            // G3D::GWindow::Settings ctor
extern "C" void __fastcall fn_0045d4c0(CRobloxWnd* self, int unusedEdx, int width, int height);
extern "C" void __fastcall fn_0045cbf0(CRobloxWnd* self, int unusedEdx, int width, int height);

// INFERRED: G3D headers not available; local stand-in for GWindow::Settings (0x60 bytes, width/height first, string at +0x40).
struct LocalWindowSettings {
    int width;
    int height;
    char pad[0x38];
    std::string title;
    int tail;
};

// INFERRED: globals at 0x962f68 (aa tier), 0x962f64, 0x96de64
extern int g_aaTier;
extern bool g_flag962f64;
extern bool g_lowQualityFlag;

extern "C" void __fastcall fn_0045cbf0(CRobloxWnd* self, int unusedEdx, int width, int height)
{
    char* base = (char*)self;
    char settingsBuf[sizeof(LocalWindowSettings)];
    fn_0045ace0(settingsBuf, 0);
    LocalWindowSettings& settings = *(LocalWindowSettings*)settingsBuf;
    settings.width = width;
    settings.height = height;

    CClientDC dc((CWnd*)self);
    RECT rc;
    GetClientRect(*(HWND*)(base + 0x20), &rc);

    int videoMemory = (int)fn_00678510();
    void* mem = fn_006a0920(0x808);
    void* ve = mem ? fn_006786c0(mem, 0) : 0;
    *(void**)(base + 0xb8) = ve;

    std::string gfx;
    char tmp[4];
    fn_005634b0(fn_00407be0(tmp), 0, &gfx);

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
        if (videoMemory < t[0]) { lowFlag = true; g_aaTier = 0; }
        else if (videoMemory < t[1]) { lowFlag = true; g_aaTier = 1; }
        else if (videoMemory > t[2]) { lowFlag = true; g_aaTier = 2; }
    } else {
        lowFlag = aaFixed != 2;
    }
    if (lowFlag != g_lowQualityFlag) g_lowQualityFlag = lowFlag;
    if (g_lowQualityFlag) *(int*)(*(char**)(base + 0xb8) + 0x7f8) = 0;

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
        // 00427b60 returns MainLogManager 0096d0fc; 00428050 is MainLogManager::MakeLogFileName (log_<id>gfx.txt)
        fn_0067a7e0(ve, 0, *(int*)(base + 0x5c) != 3, *(int*)(base + 0x20),
                    rc.right - rc.left, rc.bottom - rc.top, aa, MainLogManager::getMainLogManger()->MakeLogFileName("gfx"));
        g_flag962f64 = *(int*)(fn_00412d50() + 0x140) != 2;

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
            fn_0045d4c0(self, 0, width, height);
            return;
        }
        fn_0045b0d0();
        throw std::runtime_error(std::string("Graphics failed to initialize"));
    }
}

// INFERRED: the body at 0x49eef0 only runs the Network::Peer base constructor and stores vtable
// pointers, so it is not the real ScriptContext (005ae490). It is written as a raw-offset helper
// using the fn_<addr> convention. The Peer ctor is declared with a single __fastcall parameter
// (ecx only) because the original does not set edx before the call.
extern "C" void __fastcall fn_004b4640(void* self); // RBX::Network::Peer::Peer()

struct Local_0049eef0;

extern "C" Local_0049eef0* __fastcall fn_0049eef0(Local_0049eef0* self, int unusedEdx)
{
    char* p = (char*)self;
    fn_004b4640(self);
    *(void**)(p + 0x00) = (void*)0x822e44;
    *(void**)(p + 0x10) = (void*)0x822e38;
    *(void**)(p + 0x14) = (void*)0x822e30;
    *(void**)(p + 0x20) = (void*)0x822e28;
    *(void**)(p + 0x24) = (void*)0x822e18;
    *(void**)(p + 0x44) = (void*)0x822e08;
    *(void**)(p + 0x64) = (void*)0x822df8;
    *(void**)(p + 0x84) = (void*)0x822de8;
    *(void**)(p + 0xa4) = (void*)0x822dd8;
    *(void**)(p + 0xc4) = (void*)0x822dc8;
    *(void**)(p + 0x130) = (void*)0x822d98;
    *(void**)(p + 0x134) = (void*)0x822d8c;
    return self;
}

// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void (__thiscall *construct_bad_cast)(void *, const char *);
extern bool (__thiscall *type_info_equal)(const void *, const void *);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_0092c2d0[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

struct Holder
{
    virtual ~Holder();
    virtual const void *type() const;
};

// INFERRED: stands in for boost::bad_any_cast (derived from std::bad_cast)
struct BadCast
{
    unsigned long storage[3];
    BadCast();
    ~BadCast();
};

inline BadCast::BadCast()
{
    construct_bad_cast(this, "bad cast");
    storage[0] = reinterpret_cast<unsigned long>(g_0080ba2c);
}

extern "C" void *__cdecl fn_005ab090(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_0092c2d0)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}

// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void (__thiscall *construct_bad_cast)(void *, const char *);
extern bool (__thiscall *type_info_equal)(const void *, const void *);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_00935980[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

extern "C" void *__cdecl fn_005ab120(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_00935980)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}
