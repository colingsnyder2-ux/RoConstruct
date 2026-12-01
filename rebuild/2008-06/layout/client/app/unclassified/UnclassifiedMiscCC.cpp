namespace Ogre {
class __declspec(dllimport) Viewport {
public:
    bool getShadowsEnabled() const;
};
}

// INFERRED: the argument is a struct pointer with a 16-bit count at offset 4.
struct fn_0068bf80_Arg {
    int unk0;
    unsigned short count;
};

// INFERRED: the class is unknown, so its fields are accessed by raw byte offset.
struct fn_0068bf80_Self;

typedef bool (__thiscall *fn_0068bf80_VFn)(void*);

extern "C" bool __fastcall fn_0068bf80(fn_0068bf80_Self* self, int unusedEdx, const fn_0068bf80_Arg* arg)
{
    char* base = reinterpret_cast<char*>(self);

    if (*(base + 0x8b82) == 0) {
        Ogre::Viewport* vp = *reinterpret_cast<Ogre::Viewport**>(base + 0xbc);
        if (vp->getShadowsEnabled()) {
            void** vtbl = *reinterpret_cast<void***>(base);
            fn_0068bf80_VFn fn = reinterpret_cast<fn_0068bf80_VFn>(vtbl[0x2f0 / 4]);
            int mode;
            bool hit = false;
            if (fn(self)) {
                mode = *reinterpret_cast<int*>(base + 0x8a54);
                if (mode == 2)
                    hit = true;
            }
            if (!hit) {
                mode = *reinterpret_cast<int*>(base + 0x8a54);
                if (mode == 1 || *(base + 0x8b81) != 0)
                    hit = true;
            }
            if (hit) {
                if (arg->count > 0)
                    return false;
            }
        }
    }
    return true;
}

// INFERRED: no class headers were available, so this uses raw offsets on an opaque object.
// INFERRED: the callee names and signatures below follow the fn_<addr> convention.
// INFERRED: the SEH unwind table is left to /EHsc and not reproduced by hand.
#include <new>

struct RbxSceneManager;

extern "C" void __fastcall fn_00698890(RbxSceneManager* self, int unusedEdx); // clearScene
extern "C" void __fastcall fn_006987c0(RbxSceneManager* self, int unusedEdx); // destroyAllCameras
extern "C" void __fastcall fn_0046b070(void* self, int unusedEdx);            // inner map dtor
extern "C" void __fastcall fn_0068d1a0(void* iter, int unusedEdx);            // const_iterator::_Inc
extern "C" void __fastcall fn_00693970(void* tree, int unusedEdx, void* node); // _Tree::_Erase

// INFERRED: imported destructors (std::string dtor and Ogre::SceneManager dtor).
extern "C" __declspec(dllimport) void __fastcall fn_imp_string_dtor(void* self, int unusedEdx);
extern "C" __declspec(dllimport) void __fastcall fn_imp_SceneManager_dtor(void* self, int unusedEdx);
// INFERRED: imported vtable symbol of Ogre::QueuedRenderableVisitor (address is stored).
extern "C" __declspec(dllimport) char rgmain_vtbl_QueuedRenderableVisitor[];

// INFERRED: unknown vtables of local classes (RbxSceneManager, shared-ptr holder, visitor base).
extern "C" char g_0084ed34[];
extern "C" char g_0084ec3c[];
extern "C" char g_0084e9a4[];

typedef void (__fastcall *VFn1)(void* self, int unusedEdx, int arg);
typedef void (__fastcall *VFn0)(void* self, int unusedEdx);

extern "C" void __fastcall fn_0069e220(RbxSceneManager* self, int unusedEdx)
{
    char* base = reinterpret_cast<char*>(self);
    *reinterpret_cast<void**>(base) = g_0084ed34;

    fn_00698890(self, 0);
    fn_006987c0(self, 0);

    // Destroy the map values stored in each node of the tree at +0x4268.
    char* tree = base + 0x4268;
    void* it = **reinterpret_cast<void***>(base + 0x4280);
    for (;;)
    {
        void* head = *reinterpret_cast<void**>(tree + 0x18);
        if (it == head)
            break;
        void* val = *reinterpret_cast<void**>(reinterpret_cast<char*>(it) + 0x28);
        if (val)
        {
            fn_0046b070(val, 0);
            ::operator delete(val);
        }
        fn_0068d1a0(&it, 0);
    }

    // Tree clear
    void** head = *reinterpret_cast<void***>(tree + 0x18);
    fn_00693970(tree, 0, head[1]);
    head = *reinterpret_cast<void***>(tree + 0x18);
    head[1] = head;
    head = *reinterpret_cast<void***>(tree + 0x18);
    *reinterpret_cast<int*>(tree + 0x1c) = 0;
    head[0] = head;
    head = *reinterpret_cast<void***>(tree + 0x18);
    head[2] = head;

    // Owned object with virtual deleting destructor in slot 0.
    void* obj = *reinterpret_cast<void**>(base + 0x8be8);
    if (obj)
    {
        void** vt = *reinterpret_cast<void***>(obj);
        reinterpret_cast<VFn1>(vt[0])(obj, 0, 1);
    }

    // Embedded QueuedRenderableVisitor.
    *reinterpret_cast<void**>(base + 0x8bf0) = g_0084e9a4;
    *reinterpret_cast<void**>(base + 0x8bf0) = rgmain_vtbl_QueuedRenderableVisitor;

    // Ref-counted shared pointer member.
    void* sp = base + 0x8bd8;
    int* rc = *reinterpret_cast<int**>(base + 0x8be0);
    *reinterpret_cast<void**>(sp) = g_0084ec3c;
    if (rc)
    {
        --*rc;
        if (*rc == 0)
        {
            void** vt = *reinterpret_cast<void***>(sp);
            reinterpret_cast<VFn0>(vt[1])(sp, 0);
        }
    }

    fn_imp_string_dtor(base + 0x8bbc, 0);
    fn_imp_SceneManager_dtor(self, 0);
}

#include <string>
#include <stdlib.h>

// INFERRED: global std::string at 0x97da68 holding "q0adorn"; storage defined elsewhere
extern std::string g_0097da68;

// INFERRED: atexit destructor stub for g_0097da68 at 0x801470
extern "C" void __cdecl fn_00801470(void);

extern "C" void __cdecl fn_007f8ff0(void)
{
    new (&g_0097da68) std::string("q0adorn");
    atexit(fn_00801470);
}

// INFERRED: constructor of std::string imported via IAT slot, called thiscall
typedef void (__thiscall *StrCtor)(void*, const char*);
extern StrCtor g_basic_string_ctor_802458;

// INFERRED: atexit thunk for the global string
extern "C" void fn_008014a0(void);
extern "C" int fn_006a17af(void (*)(void));

// INFERRED: global std::string storage at 0x97daf0, literal at 0x84d750
extern char g_0097daf0[];
extern const char g_0084d750[];

extern "C" void fn_007f9050(void)
{
    g_basic_string_ctor_802458(g_0097daf0, g_0084d750);
    fn_006a17af(fn_008014a0);
}

// INFERRED: global std::string object at 0x97da84 being dynamically initialized
extern "C" std::string g_0097da84;
// INFERRED: string literal data at 0x84da30 used as the initializer
extern "C" const char g_0084da30[];

// INFERRED: atexit destructor thunk for g_0097da84
extern "C" void __cdecl fn_008014b0(void);

extern "C" void __cdecl fn_007f9070(void)
{
    new (&g_0097da84) std::string(g_0084da30);
    atexit(fn_008014b0);
}

// INFERRED: global std::string at 0x97da68 holding "q0adorn"; storage defined elsewhere
extern std::string g_0097daa0;

// INFERRED: atexit destructor stub for g_0097daa0 at 0x801470
extern "C" void __cdecl fn_008014c0(void);

extern "C" void __cdecl fn_007f9090(void)
{
    new (&g_0097daa0) std::string("q0adorn");
    atexit(fn_008014c0);
}

typedef void (__thiscall *StrCtor)(void*, const char*);

// INFERRED: imported std::string(const char*) constructor, called through the IAT
extern StrCtor g_strCtorImport;

// INFERRED: global string object at 0x97dc3c
extern char g_0097dc3c[];

// INFERRED: destructor thunk registered with atexit
extern "C" void fn_008015a0(void);

extern "C" int __cdecl atexit(void (__cdecl *)(void));

extern "C" void fn_007f9100(void)
{
    g_strCtorImport(g_0097dc3c, "RbxSceneManager");
    atexit(fn_008015a0);
}
