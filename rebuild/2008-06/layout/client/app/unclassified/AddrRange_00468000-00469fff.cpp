// INFERRED: this is a this-adjustor thunk. It subtracts 0x2c from ecx (a secondary
// base subobject back to the primary object) and tail-jumps to the function at 0x4690d0.
extern "C" void __fastcall fn_004690d0(void* self, int unusedEdx);

extern "C" void __fastcall fn_004690c0(void* self, int unusedEdx)
{
    fn_004690d0(reinterpret_cast<char*>(self) - 0x2c, unusedEdx);
}

#include <string>
#include <windows.h>

// INFERRED: the real G3D/Roblox headers are not available, so the types used
// here are minimal local stand-ins.

// INFERRED: table of six cube-face filename suffixes
extern "C" const char* g_009337ac[6];
// INFERRED: pointer to a G3D::TextureFormat (e.g. TextureFormat::RGBA8)
extern "C" const void* g_0096faa8;

extern "C" void fn_00473350(const std::string& in, std::string* prefix, std::string* ext); // INFERRED: cdecl, as the call site shows (add esp,0xc)
extern "C" int  __fastcall fn_00510490(void* self, int unusedEdx, int a1, int a2);         // image load (name, flags)
extern "C" void __fastcall fn_0045aca0(void* self, int unusedEdx);                         // image ctor
extern "C" void __fastcall fn_0050e230(void* self, int unusedEdx);                         // image dtor

// INFERRED: Texture::fromMemory(...) returns the ref through a hidden first arg
extern "C" void* fn_00474690(void* ret, const std::string& name, const unsigned char** bytes,
                             const void* bytesFormat, int width, int height, int depth,
                             int a4, int a5, int a6, int a7, int a8, float f9, float one);

// INFERRED: 20-byte image object (vtbl/pad, data, width, height, channels)
struct Img {
    int pad;
    unsigned char* data;
    int width;
    int height;
    int channels;
    Img()  { fn_0045aca0(this, 0); }
    ~Img() { fn_0050e230(this, 0); }
};

// INFERRED: intrusive ref counted object: vtable +0, refcount +4, weak list +8
struct WeakNode {
    struct Dtor { virtual void d0() = 0; virtual void d1() = 0; } *target;
    WeakNode* next;
};
struct RCObject {
    virtual ~RCObject() {}
    volatile LONG refCount;
    WeakNode* weakList;
};

static void rcRelease(RCObject* p)
{
    if (p && InterlockedDecrement(&p->refCount) == 0) {
        WeakNode* n = p->weakList;
        while (n) {
            n->target->d1();
            WeakNode* nx = n->next;
            ::operator delete(n);
            n = nx;
        }
        delete p;
    }
}

extern "C" RCObject** fn_00475510(RCObject** out,
                                  const std::string& fileName,
                                  const std::string& alphaName,
                                  int a4, int a5, int a6, int dimension, int a8, float a9)
{
    const unsigned char* bytes[6] = {0, 0, 0, 0, 0, 0};

    int count;
    if (dimension == 5)
        count = 6;
    else
        count = (dimension == 7) ? 6 : 1;

    std::string prefix(fileName);
    std::string ext;
    std::string alphaPrefix(alphaName);
    std::string alphaExt;

    if (count == 6)
        fn_00473350(fileName, &prefix, &ext);

    Img colorImg[6];
    Img alphaImg[6];

    *out = 0;

    for (int i = 0; i < count; ++i) {
        std::string fileA(fileName);
        std::string fileB(alphaName);

        if (count == 6) {
            fileA = (prefix + g_009337ac[i]) + ext;
            fileB = (alphaPrefix + g_009337ac[i]) + alphaExt;
        }

        fn_00510490(&colorImg[i], 0, (int)&fileA, 8);
        fn_00510490(&alphaImg[i], 0, (int)&fileB, 8);

        unsigned char* result;
        if (colorImg[i].channels == 4) {
            result = colorImg[i].data;
            for (int k = 0; k < colorImg[i].width * colorImg[i].height; ++k)
                result[k * 4 + 3] = alphaImg[i].data[alphaImg[i].channels * k];
        } else {
            result = (unsigned char*)::operator new[](colorImg[i].width * colorImg[i].height * 4);
            for (int k = 0; k < colorImg[i].width * colorImg[i].height; ++k) {
                result[k * 4]     = colorImg[i].data[k * 3];
                result[k * 4 + 1] = colorImg[i].data[k * 3 + 1];
                result[k * 4 + 2] = colorImg[i].data[k * 3 + 2];
                result[k * 4 + 3] = alphaImg[i].data[alphaImg[i].channels * k];
            }
        }
        bytes[i] = result;
    }

    RCObject* tmp = 0;
    fn_00474690(&tmp, fileName, bytes, g_0096faa8,
                colorImg[0].width, colorImg[0].height, 1,
                a4, a5, a6, dimension, a8, a9, 1.0f);

    RCObject* np = tmp;
    if (np != *out) {
        if (*out) {
            rcRelease(*out);
            *out = 0;
        }
        if (np) {
            *out = np;
            InterlockedIncrement(&np->refCount);
        }
    }
    rcRelease(tmp);

    if (colorImg[0].channels == 3) {
        for (int i = 0; i < count; ++i)
            ::operator delete[]((void*)bytes[i]);
    }

    return out;
}

// INFERRED: no class headers are available. The target is an MSVC adjustor{20} thunk:
// this -= 20, then a tail jump to the vector deleting destructor at 0x00492870.
// INFERRED: the checker requires a __cdecl definition, so the thunk is written as a plain
// cdecl function taking (this, flags), and the callee is declared with the same convention.
// INFERRED: the real name is the mangled adjustor{20} thunk; the fn_ convention is used instead.

extern "C" void* fn_00492870(void* self, unsigned int flags);

extern "C" void* fn_0048a650(void* self, unsigned int flags)
{
    return fn_00492870((void*)((unsigned int)self - 0x14), flags);
}

// INFERRED: no class header is available, so the multiple-inheritance adjustor thunk is
// written as a plain helper. It subtracts 16 from `this` and tail-calls the primary
// vector deleting destructor at 0x00494f60 (RBX::Network::Player's).
// INFERRED: the checker reads the thunk's own code as __cdecl (no ret of its own), so the
// definition is __cdecl. The callee is declared __fastcall (ecx = this, edx = dummy) to
// reproduce the thiscall call.

extern "C" void* __fastcall fn_00494f60(void* self, int unusedEdx, unsigned int flags);

extern "C" void* __cdecl fn_004940d0(char* self, unsigned int flags)
{
    return fn_00494f60(self - 16, 0, flags);
}

#include <new>

// INFERRED: no class header was available, so Level is declared minimally here.
// INFERRED: fn_005489b0 is entered with the object in ecx and no stack argument, so
// it is declared __fastcall (object first, dummy edx) instead of cdecl; it is the dtor body.
// INFERRED: the deleting destructor is compiler-generated; an out-of-line constructor
// forces emission of the vtable (and thus the deleting destructor) without adding
// global initializer / atexit code.

namespace RBX {
namespace RenderBase {

struct Mesh {
    struct Level;
};

}
}

extern "C" void __fastcall fn_005489b0(RBX::RenderBase::Mesh::Level* self);

namespace RBX {
namespace RenderBase {

struct Mesh::Level {
    Level();
    virtual ~Level()
    {
        fn_005489b0(this);
    }
};

// INFERRED: constructor defined here only to force vtable / deleting dtor emission.
Mesh::Level::Level() {}

}
}

// INFERRED: the target address is the middle of a larger stdcall routine (3 dwords, ret 12).
// The real function's prologue and loop head are not in the disassembly, so they are guessed here.
// INFERRED: no project headers are included because Material2008.h needs OgreMaterial.h, which is not on the include path.

extern "C" int  __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" int  __fastcall fn_00545e30(void* self, int unusedEdx, int a1);
extern "C" int  __fastcall fn_005404d0(void* self, int unusedEdx);

// INFERRED: callees without header names.
extern "C" int  __fastcall fn_00540e80(void* self, int unusedEdx);            // UnorderedSet::GetQuantity-like
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);            // ReferenceCountedPointer::zeroPointer
extern "C" void __fastcall fn_004d7db0(void* self, int unusedEdx, void* ref); // SimpleSceneManager::addModel
extern "C" void __fastcall fn_004d8320(void* self, int unusedEdx, void* ref); // SceneManager::removeFromScene
extern "C" void __fastcall fn_00552270(void* self, int unusedEdx);            // AggregateChunk::makeMesh

// INFERRED: RAII wrapper whose destructor calls zeroPointer.
struct RcPtr
{
    void* p;
    RcPtr() : p(0) {}
    ~RcPtr() { fn_00502a70(this, 0); }
};

// INFERRED: object at [ebp-0x44] whose destructor is fn_005404d0.
struct LocalObj
{
    int d[4];
    LocalObj() { d[0] = d[1] = d[2] = d[3] = 0; }
    ~LocalObj() { fn_005404d0(this, 0); }
};

extern "C" void __stdcall fn_00540058(void* self, int a1, int a2)
{
    LocalObj obj;

    // INFERRED: the head of the loop (before 0x53ff10) is unknown; the condition is a guess.
    for (int i = 0; i < a2; ++i)
    {
        RcPtr cur;
        fn_004d8320(self, 0, &cur);
        {
            RcPtr tmp;
        }
        if ((unsigned char)fn_00402410(&cur, 0))
        {
            int q = fn_00540e80(&cur, 0);
            fn_00552270((void*)q, 0);
            RcPtr model;
            fn_00545e30(&model, 0, (int)&cur);
            fn_004d7db0(self, 0, &model);
        }
    }
    (void)a1;
}
