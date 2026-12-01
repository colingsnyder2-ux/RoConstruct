// INFERRED: object at +8 is a G3D::ReferenceCountedPointer<VertexAndPixelShader>; the callee is its private zeroPointer(), called directly on this+8.
struct fn_00540370_Object {
    char pad[8];
};

extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);

extern "C" void __fastcall fn_00540370(fn_00540370_Object* self, int unusedEdx)
{
    fn_00502a70((char*)self + 8, 0);
}

// INFERRED: no class header was provided. The object is a G3D::ReferenceCountedObject
// subclass with a DataStructures::RangeNode<unsigned int> member at +0xC.
// The base and member constructors are called through fn_ externs.

struct Fn00540390Object;

extern "C" void __fastcall fn_00472990(void* self, int unusedEdx); // G3D::ReferenceCountedObject::ReferenceCountedObject
extern "C" void __fastcall fn_007188c0(void* self, int unusedEdx); // DataStructures::RangeNode<unsigned int>::RangeNode
extern "C" int __fastcall fn_00540560(void* self, int unusedEdx);

// INFERRED: vtable of the derived class (unknown symbol), declared as an unknown global.
extern "C" void* g_0082cef0[];

extern "C" Fn00540390Object* __fastcall fn_00540390(Fn00540390Object* self, int unusedEdx)
{
    char* p = reinterpret_cast<char*>(self);
    fn_00472990(p, 0);
    fn_007188c0(p + 0xc, 0);
    *reinterpret_cast<void***>(p) = g_0082cef0;
    fn_00540560(p + 0xc, 0);
    return self;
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
