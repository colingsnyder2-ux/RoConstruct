#include "G3D/Matrix3.h"
#include "G3D/g3dmath.h"

// INFERRED: the argument is a Matrix3 passed by pointer or reference (same ABI),
// and the function checks that every element is finite.
extern "C" bool fn_0053f970(const G3D::Matrix3* m)
{
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (!G3D::isFinite((double)(*m)[r][c])) {
                return false;
            }
        }
    }
    return true;
}

#include "G3D/Vector3.h"

// INFERRED: cdecl helper taking Vector3*; threshold double at 0x82cef8 is unknown, 1e-5 guessed.
extern "C" bool fn_0053f9e0(const G3D::Vector3* v)
{
    if (!v->isFinite())
        return false;
    for (int i = 0; i < 3; ++i) {
        if (!(G3D::abs((double)(*v)[i]) > 1e-5))
            return false;
    }
    return true;
}

// INFERRED: The supplied symbols for 0x00541030, 0x0071f210,
// 0x004e6c00, and 0x00502a70 appear to be folded functions.
// Their displayed signatures do not establish the actual object types
// and ABIs used here. A linkable, byte-exact definition is unresolved.
//
// Observed control flow:
// enabled: erase from self+0x48; if erased, insert into self+0x28;
//          call fn_0053f340(self, node).
// disabled: erase from self+0x28; if erased, insert into self+0x48;
//           obtain a handle from node; if valid, call fn_005400f0;
//           call fn_0053f470(self, node); release the handle.

// INFERRED: RenderLib/Material2008.h pulls in OgreMaterial.h, which is not available here.
// To avoid including it I declare a minimal local AggregateChunk with the real
// member name; makeMesh is defined elsewhere (AggregateChunkBuild2008.cpp).
// Assumes makeMesh is non-virtual and not in a namespace.
class AggregateChunk {
public:
    void makeMesh();
};

// INFERRED: all the opaque helper types below are guesses; the symbol names in the
// disassembly comments do not match the real callees.
struct Pair2 { int a; int b; };

extern "C" unsigned dat_00942df8;
extern "C" int dat_00972890;

extern "C" unsigned __fastcall fn_00546320(void* self, int unusedEdx);
extern "C" const unsigned* fn_004fd410(const unsigned* a, const unsigned* b);

extern "C" int __fastcall fn_005528a0(void* self, int unusedEdx, int a1);
extern "C" Pair2* __fastcall fn_00540660(void* self, int unusedEdx, void* a1);
extern "C" Pair2* __fastcall fn_00540630(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_00545da0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" int __fastcall fn_00540780(void* self, int unusedEdx);
extern "C" void* __fastcall fn_00552bb0(void* self, int unusedEdx, int a1);
extern "C" char __fastcall fn_00541120(void* self, int unusedEdx);
extern "C" void* fn_006a0920(int a1);
extern "C" void* __fastcall fn_00551f30(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_00540690(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_00540530(void* self, int unusedEdx, void* a1);
extern "C" char __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" int __fastcall fn_00545e30(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_005404d0(void* self, int unusedEdx);

extern "C" int __fastcall fn_00541160(void* self, int unusedEdx);
extern "C" char __fastcall fn_00540f20(void* self, int unusedEdx, void* other);
extern "C" void* __fastcall fn_005462c0(void* self, int unusedEdx);
extern "C" int __fastcall fn_005411a0(void* self, int unusedEdx, void* other);
extern "C" int __fastcall fn_005410b0(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540f50(void* self, int unusedEdx);
extern "C" int* __fastcall fn_00541180(void* self, int unusedEdx);
extern "C" int __fastcall fn_004e6030(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00541100(void* self, int unusedEdx, void* a1);
extern "C" char* __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" int __fastcall fn_00502a70(void* self, int unusedEdx);
extern "C" int __fastcall fn_0071f210(void* self, int unusedEdx);
extern "C" int __fastcall fn_004d8320(void* self, int unusedEdx, void* a1);
extern "C" int __fastcall fn_004d7db0(void* self, int unusedEdx, void* a1);

extern "C" void __fastcall fn_0053fe10(char* self, int unusedEdx, void* sceneMgr, int a2, int a3)
{
    void* body = self + 0xc;

    if (fn_00546320(body, 0) * 4 < dat_00942df8)
        return;

    unsigned q = fn_00546320(body, 0) / dat_00942df8;
    unsigned one = 1;
    unsigned v = *fn_004fd410(&one, &q);

    char grid[0x30];
    fn_005528a0(grid, 0, (int)v);

    Pair2 tmpA, tmpB;
    Pair2* pMax = fn_00540660(body, 0, &tmpA);
    Pair2* pMin = fn_00540630(body, 0, &tmpB);
    fn_00545da0(grid, 0, pMin->a, pMin->b, pMax->a, pMax->b);
    fn_00540780(body, 0);

    void* cell = fn_00552bb0(grid, 0, 5);

    Pair2 cur, end;
    fn_00540630(cell, 0, &cur);
    fn_00540660(cell, 0, &end);

    for (;; fn_00541160(&cur, 0))
    {
        if (!fn_00540f20(&cur, 0, &end))
            break;

        Pair2 ib, ie;
        char* inner = (char*)fn_005462c0(&cur, 0) + 0xc;
        fn_00540630(inner, 0, &ib);
        inner = (char*)fn_005462c0(&cur, 0) + 0xc;
        fn_00540660(inner, 0, &ie);

        if (fn_005411a0(&ie, 0, &ib) < 4)
            continue;

        char chunkPtr[4];
        fn_005410b0(chunkPtr, 0);

        for (;; fn_00540f50(&ib, 0))
        {
            if (!fn_00540f20(&ib, 0, &ie))
                break;

            char item[4];
            fn_004e6030(item, 0, *fn_00541180(&ib, 0));

            if (!fn_00541120(chunkPtr, 0))
            {
                void* mem = fn_006a0920(0x108);
                void* obj = 0;
                if (mem)
                    obj = fn_00551f30(mem, 0, item);
                fn_00541100(chunkPtr, 0, obj);
            }

            fn_00540690(fn_00540e80(chunkPtr, 0) + 0xf0, 0, item);
            fn_00540530((char*)fn_0071f210(item, 0) + 0x20, 0, chunkPtr);
            dat_00972890 = dat_00972890 + 1;
            fn_004d8320(sceneMgr, 0, item);
            fn_00502a70(item, 0);
        }

        if (fn_00402410(chunkPtr, 0))
        {
            // INFERRED: AggregateChunk is the object held by the pointer.
            ((AggregateChunk*)fn_00540e80(chunkPtr, 0))->makeMesh();
            char copy[4];
            fn_00545e30(copy, 0, chunkPtr);
            fn_004d7db0(sceneMgr, 0, copy);
            fn_00502a70(copy, 0);
        }
        fn_00502a70(chunkPtr, 0);
    }

    fn_005404d0(grid, 0);
}

#include <locale>

#pragma optimize("g", off)
#pragma strict_gs_check(on)

// INFERRED: Local layouts follow the supplied codegen analog.
struct Local_00540240_Node;

extern "C" int __fastcall fn_00540fb0(void* self, int unusedEdx, Local_00540240_Node* node);
extern "C" int __fastcall fn_00540b10(void* self, int unusedEdx, void* result, void* value);

struct Local_00540240_Ctype : std::ctype<char>
{
    static __forceinline void destroy(void* value)
    {
        static_cast<Local_00540240_Ctype*>(value)->std::ctype<char>::~ctype();
    }
};

struct Local_00540240_Handle
{
    Local_00540240_Node* pointer;
    void* control;

    __forceinline Local_00540240_Handle(Local_00540240_Node* node)
    {
        fn_00540fb0(this, 0, node);
    }

    __forceinline ~Local_00540240_Handle()
    {
        Local_00540240_Ctype::destroy(this);
    }
};

struct Local_00540240_Iterator
{
    Local_00540240_Node* node;
    void* owner;
};

struct Local_00540240_InsertResult
{
    Local_00540240_Iterator position;
    bool inserted;
};

struct Local_00540240_Bucket
{
    unsigned char storage[32];
};

struct Local_00540240
{
    unsigned char padding[40];
    Local_00540240_Bucket first;
    Local_00540240_Bucket second;
};

extern "C" void __fastcall fn_00540240(
    Local_00540240* self, int unusedEdx, Local_00540240_Node* node, bool flag)
{
    if (flag)
    {
        {
            Local_00540240_Handle value(node);
            Local_00540240_InsertResult result;
            fn_00540b10(&self->first, 0, &result, &value);
        }
        do {} while (0);
        do {} while (0);
    }
    else
    {
        {
            Local_00540240_Handle value(node);
            Local_00540240_InsertResult result;
            fn_00540b10(&self->second, 0, &result, &value);
        }
        do {} while (0);
        do {} while (0);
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
