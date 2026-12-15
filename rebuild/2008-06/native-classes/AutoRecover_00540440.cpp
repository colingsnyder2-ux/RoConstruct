// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: no class headers were provided, so the object is treated as an opaque
// pointer. It is a deleting-less destructor body for a class deriving from
// G3D::ReferenceCountedObject (primary base at +0) and RBX::IRenderable (at +0xc).
// INFERRED: fn_005405d0 is called with no stack args, unlike the 6-arg declaration
// given; the disassembly pushes nothing before the call.
extern "C" void __fastcall fn_005405d0(void* self, int unusedEdx);
// RBX::IRenderable::~IRenderable
namespace RBX { class IRenderable { public: ~IRenderable(); }; }
// 0047d410: RBX::IRenderable::~IRenderable (registry pdb mangling).
// G3D::ReferenceCountedObject::~ReferenceCountedObject
namespace G3D { class ReferenceCountedObject { public: virtual ~ReferenceCountedObject(); }; }
// 007accf0: G3D::ReferenceCountedObject::~ReferenceCountedObject (registry ??1ReferenceCountedObject@G3D@@UAE@XZ).

extern "C" void __fastcall fn_00540440(void* self, int unusedEdx)
{
    // INFERRED: the SEH/unwind state machine (1 -> 0 -> -1) from the original
    // is produced by the compiler from the nested destructor sequence; the
    // /EHsc frame itself is not reproduced explicitly here.
    char* p = static_cast<char*>(self);
    fn_005405d0(p + 0xc, 0);
    reinterpret_cast<RBX::IRenderable*>(p + 0xc)->~IRenderable(); // 0047d410
    reinterpret_cast<G3D::ReferenceCountedObject*>(self)->G3D::ReferenceCountedObject::~ReferenceCountedObject(); // 007accf0
}
