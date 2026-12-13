#include <boost/thread/once.hpp>   // 00557330 boost::call_once (Boostonce.cpp exact)
extern "C" char g_0083fe40[];
extern "C" char g_008402a4[];
extern "C" char g_0097b11c[];

// INFERRED: layout from the disassembly; PropertyDescriptor header is 0x18 bytes, then type at +0x18 and binding at +0x1c.
struct Local_005eea70 {
    unsigned int vtable;
    unsigned int pad[5];
    void* type;
    void* binding;
};

struct Local_005eea70_Binding {
    unsigned int vtable;
    unsigned int getter;
    unsigned int setter;
};

extern "C" void fn_005ed620();
extern "C" void* fn_005ed5c0();
extern "C" void* fn_0059c7f0();
extern "C" void __fastcall fn_0056c650(Local_005eea70* self, int unusedEdx,
                                       void* owner, void* type,
                                       unsigned int a, unsigned int b,
                                       unsigned int flags);

extern "C" Local_005eea70* __fastcall fn_005eea70(Local_005eea70* self, int unusedEdx,
                                                  unsigned int a, unsigned int b,
                                                  unsigned int getter, unsigned int setter,
                                                  unsigned int flags)
{
    boost::call_once(fn_005ed620, *reinterpret_cast<long*>(reinterpret_cast<void*>(g_0097b11c)));
    void* type = fn_005ed5c0();
    fn_0056c650(self, 0, fn_0059c7f0(), type, a, b, flags);
    self->type = type;
    self->vtable = (unsigned)g_008402a4;
    Local_005eea70_Binding* bnd =
        reinterpret_cast<Local_005eea70_Binding*>((int)::operator new(0xc));
    if (bnd) {
        bnd->vtable = (unsigned)g_0083fe40;
        bnd->getter = getter;
        bnd->setter = setter;
    }
    self->binding = bnd;
    return self;
}

// INFERRED: BoundProp<TextureId,1> layout from disassembly: object at 0x97b414,
// owned pointer at +0x18, vtable pointer at +0 reset to base descriptor vtable (0x80b730).
// INFERRED: owned type has an empty non-trivial dtor, so delete keeps its null check.
extern "C" char g_vtbl_0080b730[];

struct OwnedValue {
    int v;
    ~OwnedValue() {}
};

struct BoundPropTextureIdLayout {
    void* vtbl;
    int pad[5];
    OwnedValue* owned;
};

BoundPropTextureIdLayout prop_SkyRt;

// dynamic atexit destructor for Sky::prop_SkyRt
extern "C" void fn_007ffc30(void)
{
    delete prop_SkyRt.owned;
    prop_SkyRt.vtbl = g_vtbl_0080b730;
}

// INFERRED: minimal local layout; real headers not available. Member at +0x18 is
// a heap pointer freed in ~BoundProp (typed delete => null check), then the base
// dtor resets the vptr (0x80b730).
// INFERRED: dtors are throw() so no EH unwind frame is emitted (target has none).
namespace RBX {
class TextureId {};
class Sky;
namespace Reflection {
class PropDescriptor {
public:
    int pad[5];
    PropDescriptor() {}
    virtual ~PropDescriptor() throw() {}
};
template <class T, int N>
class BoundProp : public PropDescriptor {
public:
    char* storage;
    BoundProp() : storage(0) {}
    virtual ~BoundProp() throw() { delete storage; }
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

// INFERRED: no headers available for BoundProp<TextureId,1>; layout from disassembly only.
// Target is a dynamic atexit destructor with no linkable class-member name, so use the fn_ convention.
#include <new>

struct PropObj {
    const void* vtbl;   // +0x00
    char pad[0x1c - 4];
    void* owned;        // +0x1c, deleted in dtor
};

extern PropObj g_0097b128;          // RBX::Sky::prop_SkyRt
extern const char g_0080b730[];     // base descriptor vtable

extern "C" void fn_007ffe90(void)
{
    if (g_0097b128.owned)
        operator delete(g_0097b128.owned);
    g_0097b128.vtbl = g_0080b730;
}

// INFERRED: this is a deleting-less destructor body of an RBX render Chunk
// subclass. The original code has an MSVC SEH frame for member-by-member
// unwinding, which is not reproduced here. The frame comes from member
// destructors that may throw, and these helpers are declared as C functions.

extern "C" {
    // INFERRED: global counters (instance count, etc.) at fixed addresses
    extern int g_counter_0097288c;
    extern int g_polygonTotal_00972890;
    extern int g_counter_00972894;

    // INFERRED: vtable symbol at 0x82d258
    extern char g_vtbl_0082d258[];

    unsigned int __fastcall fn_00546320(void* self, int unusedEdx); // ConvexBody::getPolygonCount
    int __fastcall fn_005405d0(void* self, int unusedEdx);
    void __fastcall fn_006433e0(void* self, int unusedEdx);         // G3D::Array<Edge*>::~Array
    void __fastcall fn_00502a70(void* self, int unusedEdx);         // ReferenceCountedPointer::zeroPointer
    void __fastcall fn_0047d410(void* self, int unusedEdx);         // IRenderable::~IRenderable
    void __fastcall fn_004e81d0(void* self, int unusedEdx);         // RenderBase::Chunk::~Chunk
}

extern "C" void __fastcall fn_00552160(void* self, int unusedEdx)
{
    char* p = (char*)self;

    *(void**)p = (void*)g_vtbl_0082d258;

    g_counter_0097288c += 1;
    g_counter_00972894 -= 1;

    g_polygonTotal_00972890 -= (int)fn_00546320(p + 0xf0, 0);
    fn_005405d0(p + 0xf0, 0);

    fn_006433e0(p + 0xe4, 0);
    fn_006433e0(p + 0xd8, 0);
    fn_00502a70(p + 0xb8, 0);
    fn_0047d410(p + 0x30, 0);
    fn_00502a70(p + 0x2c, 0);
    fn_00502a70(p + 0x28, 0);

    fn_004e81d0(self, 0);
}

// Ownerless candidate: func_007f9f0c
// 40 bytes, symbol: func_007f9f0c
// Lease: ownerless:007f9f0c (RBX::unknown, colin, expires ~2026-11-19 08:45)
// Status: investigated but not matched - nearest byte-exact matches are inactive
//
// Assembly:
//   call dword ptr [0x8022b8]  ; KERNEL32.dll!GetProcessHeap
//   push 0x801954  ; fn_00801954 [unit? seg_00800000]
//   mov dword ptr [0x97f2e0], 0x871f58
//   mov dword ptr [0x97f2e4], eax
//   mov byte ptr [0x97f2e8], 0
//   call 0x6a17af  ; fn_006a17af [unit? ActiveDocView]
//   pop ecx
//   ret
//
// Investigation status:
//   - No RTTI descriptors referenced
//   - No recorded failures in the matching system
//   - 87% assembly shape match with 007f51f0 (XTP struct-related, already has source)
//   - 3 nearest byte-exact matched functions (sim=0.09, size=43):
//       * 007f8190: RBX::Rocket (inactive) - evidence in native-headers/v8datamodel/Rocket.h
//       * 007f7990: RBX::Tool (inactive) - evidence in native-headers/v8datamodel/Tool.h
//       * 007f7960: RBX::Tool (inactive) - evidence in native-headers/v8datamodel/Tool.h
//   - Data segment writes to absolute addresses 0x97f2e0, 0x97f2e4, 0x97f2e8
//   - Function calls GetProcessHeap and ActiveDocView unit function
//
// Conclusion:
//   This function cannot be matched with byte-exact proof based on currently
//   available evidence. The nearest candidates are all marked inactive,
//   and no structural facts or RTTI can be used to recover ownership.
//   Case parked with evidence. Do not invent class/fields/ABI.
//
// Lease: ownerless:007f9f0c -- RBX::unknown -- expires when lease released.
