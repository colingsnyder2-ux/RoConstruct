#include <string>
#include <new>
#include <stdlib.h>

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

// INFERRED: the owning class is unknown, so the object is accessed through raw
// byte offsets, and the virtual calls go through the vtable by offset.
namespace Ogre {
class Viewport {
public:
    __declspec(dllimport) bool getShadowsEnabled() const;
};
}

typedef bool (__fastcall *VBoolFn)(void* self, int unusedEdx);

struct ArgObj2 {
    virtual void v00() {}
};

static inline bool callVirt(void* obj, unsigned byteOffset)
{
    void** vtbl = *(void***)obj;
    VBoolFn fn = (VBoolFn)vtbl[byteOffset / 4];
    return fn(obj, 0);
}

// INFERRED: arg1 is a struct with a 16-bit count at +4; arg2 is an object with a virtual at vtable+0x30.
extern "C" bool __fastcall fn_0068bfe0(void* self, int unusedEdx, void* arg1, void* arg2)
{
    char* p = (char*)self;

    if (*(unsigned char*)(p + 0x8b82) == 0) {
        Ogre::Viewport* vp = *(Ogre::Viewport**)(p + 0xbc);
        if (vp->getShadowsEnabled()) {
            if (callVirt(self, 0x2ec)) {
                if (*(int*)(p + 0x8a54) == 2) {
                    if (callVirt(arg2, 0x30)) {
                        if (*(unsigned char*)(p + 0x8af8) == 0)
                            return false;
                    }
                }
                bool cond = false;
                if (callVirt(self, 0x2f0) && *(int*)(p + 0x8a54) == 2)
                    cond = true;
                else if (*(int*)(p + 0x8a54) == 1)
                    cond = true;
                else if (*(unsigned char*)(p + 0x8b81) != 0)
                    cond = true;
                if (cond) {
                    if (*(unsigned short*)((char*)arg1 + 4) != 0)
                        return false;
                }
            }
        }
    }
    return true;
}

// INFERRED: no headers were available, so the types below are minimal local stand-ins.
namespace Ogre {
    class Matrix4 {
    public:
        float m[4][4];
        __declspec(dllimport) static const Matrix4 IDENTITY;
    };
}

// INFERRED: the class and argument types are unknown; members are reached by raw offset.
struct Renderer;
struct StateArg;

typedef void (__stdcall *SetMatrixFn)(const Ogre::Matrix4* m);
typedef void (__stdcall *MulMatrixFn)(const Ogre::Matrix4* a, Ogre::Matrix4* out, int flag);
typedef void (__stdcall *ApplyMatrixFn)(Ogre::Matrix4* m);

extern "C" void __fastcall fn_0068c410(Renderer* self, int unusedEdx, StateArg* arg)
{
    char* s = reinterpret_cast<char*>(self);
    char* a = reinterpret_cast<char*>(arg);
    Ogre::Matrix4 tmp;

    if (a[0x26]) {
        // INFERRED: device object at this+0x34 exposes a vtable; slot 0x68 sets a matrix
        void* dev = *reinterpret_cast<void**>(s + 0x34);
        void** vt = *reinterpret_cast<void***>(dev);
        // INFERRED: thiscall with one stack arg; callee pops it
        reinterpret_cast<SetMatrixFn>(vt[0x68 / 4])(&Ogre::Matrix4::IDENTITY);
        s[0x41d8] = 1;
    }
    if (a[0x25]) {
        void* dev = *reinterpret_cast<void**>(s + 0x34);
        void** vt = *reinterpret_cast<void***>(dev);
        reinterpret_cast<MulMatrixFn>(vt[0x110 / 4])(&Ogre::Matrix4::IDENTITY, &tmp, 0);
        dev = *reinterpret_cast<void**>(s + 0x34);
        vt = *reinterpret_cast<void***>(dev);
        reinterpret_cast<ApplyMatrixFn>(vt[0x6c / 4])(&tmp);
        s[0x41d9] = 1;
    }
}

namespace Ogre {
class Matrix4;
class __declspec(dllimport) Camera {
public:
    const Matrix4& getViewMatrix(bool) const;
};
}

#define P4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();

// INFERRED: vtable layout from slot offsets 0x68/0x6c (sink) and 0x148 (camera); padding slots unused
struct ViewSink {
    P4(a) P4(b) P4(c) P4(d) P4(e) P4(f)
    virtual void padg(); virtual void padh();
    virtual void setViewMatrix(const Ogre::Matrix4* m);
    virtual void setSecond(const void* p);
};

struct CameraV {
    P4(a) P4(b) P4(c) P4(d) P4(e) P4(f) P4(g) P4(h) P4(i) P4(j)
    P4(k) P4(l) P4(m) P4(n) P4(o) P4(p) P4(q) P4(r) P4(s)
    virtual void padt(); virtual void padu();
    virtual const void* getSecond();
};

// INFERRED: layout from disassembly
struct ViewOwner {
    char pad0[0x34];
    ViewSink* sink;
    char pad1[0xb8 - 0x38];
    Ogre::Camera* camera;
    char pad2[0x41d8 - 0xbc];
    bool dirtyView;
    bool dirtySecond;
};

extern "C" void __fastcall fn_0068c480(ViewOwner* self, int unusedEdx)
{
    if (self->dirtyView) {
        self->sink->setViewMatrix(&self->camera->getViewMatrix(true));
        self->dirtyView = false;
    }
    if (self->dirtySecond) {
        self->sink->setSecond(((CameraV*)self->camera)->getSecond());
        self->dirtySecond = false;
    }
}

// INFERRED: red-black tree node (std::map-style); _Left is the first field, _Isnil is at offset 0x39.
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad[0x39 - 3 * sizeof(TreeNode*)];
    char isNil;
};

// INFERRED: walks left until the left child is the sentinel; returns the leftmost node (tree minimum).
extern "C" TreeNode* fn_0068d120(TreeNode* node)
{
    TreeNode* next = node->left;
    while (!next->isNil) {
        node = next;
        next = node->left;
    }
    return node;
}

// The original calls this through the import pointer at 0x802890, so it is declared dllimport.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is an MSVC 2008 std::set/map iterator operator++ (checked iterator).
// Layout: [0] = container/proxy pointer, [4] = current node pointer.
struct RbNode {
    RbNode* left;    // +0
    RbNode* parent;  // +4
    RbNode* right;   // +8
    char    pad[0x39 - 0xc];
    char    isnil;   // +0x39
};

struct RbIter {
    void*   cont;
    RbNode* ptr;
};

extern "C" void __fastcall fn_0068d210(RbIter* self, int unusedEdx)
{
    if (self->cont == 0)
        _invalid_parameter_noinfo();

    RbNode* node = self->ptr;
    if (node->isnil) {
        _invalid_parameter_noinfo();
        return;
    }

    RbNode* r = node->right;
    if (!r->isnil) {
        RbNode* n = r;
        RbNode* l = n->left;
        while (!l->isnil) {
            n = l;
            l = n->left;
        }
        self->ptr = n;
        return;
    }

    RbNode* p = node->parent;
    while (!p->isnil && self->ptr == p->right) {
        self->ptr = p;
        p = p->parent;
    }
    self->ptr = p;
}

// INFERRED: local opaque Ogre::TexturePtr (12 bytes, imported operator=) stands in for the real header.
namespace Ogre {
class __declspec(dllimport) TexturePtr {
public:
    TexturePtr& operator=(const TexturePtr& r);
private:
    void* a;
    void* b;
    void* c;
};
}

extern "C" Ogre::TexturePtr* fn_0068e0b0(Ogre::TexturePtr* first, Ogre::TexturePtr* last, Ogre::TexturePtr* dest)
{
    Ogre::TexturePtr* end = dest + (last - first);
    for (; first != last; ++first, ++dest)
        *dest = *first;
    return end;
}
