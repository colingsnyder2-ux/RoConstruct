// INFERRED: no class header was available, so the layouts below are
// reconstructed from the disassembly's offsets only.

struct IFloatSource {
    // INFERRED: slots 0..8 are unknown virtuals; slots 9 (+0x24) and 10 (+0x28) return float.
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual float f24();
    virtual float f28();
};

struct Entry {
    char pad0[0x34];
    IFloatSource* src;
    char pad1[0x44 - 0x38];
};

struct Owner {
    char pad0[0x268];
    Entry* entries;
    int entryCount;
    char pad1[0x274 - 0x270];
    char arrA[0x280 - 0x274]; // G3D::Array<const void*> at +0x274
    char arrB[0x28c - 0x280]; // G3D::Array<const void*> at +0x280
    char arrC[12];            // G3D::Array<const void*> at +0x28c
};

// G3D::Array<const void*>::append(const void* const&)
extern "C" void __fastcall fn_00503090(void* arr, int unusedEdx, const void* const* item);

extern "C" void __fastcall fn_00503540(Owner* self, int unusedEdx)
{
    // INFERRED: comparison constant at 0x8135c4 is 0.0f
    for (int i = 0; i < self->entryCount; ++i) {
        const void* e = &self->entries[i];
        if (self->entries[i].src) {
            if (self->entries[i].src->f28() > 0.0f) {
                fn_00503090(self->arrC, 0, &e);
            } else {
                fn_00503090(self->arrA, 0, &e);
                if (self->entries[i].src->f24() > 0.0f) {
                    fn_00503090(self->arrB, 0, &e);
                }
            }
        }
    }
}

// INFERRED: no project headers are available, so every type here is a local
// stand-in and every callee is an fn_<address> extern.

extern "C" __declspec(dllimport) unsigned int __stdcall glGetError(void);

// Callees (the thiscall ones are declared __fastcall with a dummy edx).
extern "C" int  __fastcall fn_00442cd0(void* self, int unusedEdx, int a1);        // List<RegisteredCommand>::Size
extern "C" void __cdecl    fn_004763d0(void* out, unsigned int size, int hint);   // VARArea::create
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);                // zeroPointer
extern "C" void* __fastcall fn_00502ab0(void* self, int unusedEdx, const void* src); // VAR::operator=

// INFERRED: ReferenceCountedPointer<VARArea> stand-in, one pointer wide.
struct RefPtr {
    void* p;
};
extern "C" RefPtr* __fastcall fn_004f0820(RefPtr* self, int unusedEdx, const RefPtr* src); // copy ctor
extern "C" void*   __fastcall fn_00502910(void* self, int unusedEdx, const void* arr, RefPtr area); // VAR ctor from Array
extern "C" int     __fastcall fn_00551400(void* self, int unusedEdx, int a1, RefPtr a2);

struct AreaRef {
    RefPtr r;
    AreaRef() { r.p = 0; }
    AreaRef(const AreaRef& o) { fn_004f0820(&r, 0, &o.r); }
    ~AreaRef() { fn_00502a70(&r, 0); }
};

// INFERRED: by-value RefPtr arguments are copy-constructed via fn_004f0820 at the call site.
struct RefPtrArg : RefPtr {
    RefPtrArg(const AreaRef& a) { fn_004f0820(this, 0, &a.r); }
};

// INFERRED: temporary VAR, at most 0x28 bytes (the stack slots are 0x28 apart).
struct VarTmp {
    char b[0x28];
    ~VarTmp() { fn_00502a70(this, 0); }
};

// INFERRED: global names and types are guesses; addresses are in the comments.
extern unsigned char g_renderBatchDirty;   // 0x9738a1
extern char g_batchVerts[];                // 0x9738f0
extern char g_batchArrayB[];               // 0x9738fc
extern char g_batchArrayC[];               // 0x973934
extern char g_batchArrayD[];               // 0x973928
extern char g_varA[];                      // 0x9738d0
extern char g_varB[];                      // 0x973940
extern char g_varC[];                      // 0x973960
extern char g_varD[];                      // 0x973908

extern "C" void fn_00548cb0()
{
    if (!g_renderBatchDirty) {
        return;
    }

    // Drain the GL error queue.
    unsigned int err = glGetError();
    while (err != 0) {
        err = glGetError();
    }

    AreaRef area;
    {
        int n = fn_00442cd0(g_batchVerts, 0, 0);
        fn_004763d0(&area.r, (unsigned int)(n * 0x2c + 0x400), 0);
    }

    {
        VarTmp t;
        fn_00502ab0(g_varA, 0, fn_00502910(&t, 0, g_batchVerts, RefPtrArg(area)));
    }
    {
        VarTmp t;
        fn_00502ab0(g_varB, 0, fn_00502910(&t, 0, g_batchArrayB, RefPtrArg(area)));
    }
    {
        VarTmp t;
        fn_00502ab0(g_varC, 0, (void*)fn_00551400(&t, 0, (int)g_batchArrayC, RefPtrArg(area)));
    }
    {
        VarTmp t;
        fn_00502ab0(g_varD, 0, fn_00502910(&t, 0, g_batchArrayD, RefPtrArg(area)));
    }

    g_renderBatchDirty = 0;
}

extern "C" int __fastcall fn_0054aca0(void* self, int unusedEdx, double a1);
extern "C" int __fastcall fn_0054ae90(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" void* __fastcall fn_004e6030(void* self, int unusedEdx, int tex);

// INFERRED: arg1 is the sret slot (ReferenceCountedPointer<Texture>*), arg2 is a float widened to double for the first callee.
extern "C" void* __fastcall fn_00548f80(void* self, int unusedEdx, void* ret, float f)
{
    int a = fn_0054aca0(self, 0, (double)f);
    int b = fn_0054ae90((char*)self + 0xc, 0, a);
    int q = fn_00540e80((void*)b, 0);
    fn_004e6030(ret, 0, q);
    return ret;
}

namespace G3D {
class RenderDevice {
public:
    void endIndexedPrimitives();
};
}

// INFERRED: global byte flag at 0x009738a1, name invented
extern "C" unsigned char g_flag_009738a1;

extern "C" void fn_00549030(G3D::RenderDevice* device)
{
    if (g_flag_009738a1 == 0) {
        device->endIndexedPrimitives();
    }
}

#include <new>

// INFERRED: the original unit was compiled without optimization (ebp frame,
// "this" spilled to [ebp-4]), so optimization is turned off for this code.
#pragma optimize("", off)

namespace RBX {
namespace RenderNew {
// INFERRED: minimal class declaration; the real header was not provided.
// The destructor is only declared, not defined, so the compiler emits a
// call to ??1TextureProxy@RenderNew@RBX@@UAE@XZ (0x7ae3b0) from the
// compiler-generated deleting destructor (the target function).
class TextureProxy {
public:
    TextureProxy() {}
    virtual ~TextureProxy();
};
}
}

namespace {
// INFERRED: file-local helper that odr-uses the inline constructor, forcing the
// compiler to emit TextureProxy's vtable and with it the compiler-generated
// __thiscall deleting destructor (this function). Not a definition of the target.
RBX::RenderNew::TextureProxy* emitTextureProxyVtable(void* mem)
{
    return new (mem) RBX::RenderNew::TextureProxy();
}

// Keep the helper referenced so it (and the vtable) is not discarded.
RBX::RenderNew::TextureProxy* (* volatile s_keepTextureProxyVtable)(void*) = &emitTextureProxyVtable;
}
