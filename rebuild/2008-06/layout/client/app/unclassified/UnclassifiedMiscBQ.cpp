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

// INFERRED: the layout is guessed. The object at 0x97b7fc has a vtable at +0, and a heap pointer at +0x18 (0x97b814) that the base destructor frees. 0x80b730 is the base-class vtable that the derived destructor stores during teardown.

namespace RBX {
class TextureId {};

namespace Reflection {
class PropDescriptorBase {
public:
    PropDescriptorBase() : owned(0) {}
    virtual ~PropDescriptorBase() { if (owned) operator delete(owned); }
    int pad[5]; // INFERRED: fills the gap between the vtable and the pointer at +0x18
    void* owned;
};

template<class T, int N>
class BoundProp : public PropDescriptorBase {
public:
    BoundProp() {}
    virtual ~BoundProp() {}
};
}

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

// INFERRED: CWnd::Default is protected, and the flag at +0xa8 is a byte member of the
// CWnd-derived class. The class is unknown, so the target is a fixed-name extern "C" helper.
extern "C" long __fastcall fn_006a0c68(void* self);

struct Fn0045aff0Self {
    char pad[0xa8];
    unsigned char flag; // INFERRED: byte tested at +0xa8
};

extern "C" int __fastcall fn_0045aff0(Fn0045aff0Self* self, int unusedEdx, int arg1)
{
    if (self->flag != 0) {
        return fn_006a0c68(self);
    }
    return 1;
}

// INFERRED: operator new is really a 1-arg cdecl (only 0x28 is pushed).
extern "C" void* fn_006a0920(unsigned size);
extern "C" int __fastcall fn_00555f00(void* self, int unusedEdx, int a1);

// INFERRED: the real copy-constructor (fn_00555f00) is a true __thiscall member
// returning 'this'. It is declared here as a member so the compiler emits a
// plain thiscall (no edx setup) and reuses the returned eax as the result of
// the new-expression. The linker alias below ties it to the fn_ symbol.
#pragma comment(linker, "/alternatename:??0HolderClone@@QAE@PBX@Z=@fn_00555f00@12")

// INFERRED: layout of holder<boost::function<void(shared_ptr<Instance>)>>:
// vptr at 0, 'held' at +8, total size 0x28.
struct HolderClone
{
    char data[0x28];

    static void* operator new(unsigned size)
    {
        return fn_006a0920(size);
    }
    static void operator delete(void*) {}

    HolderClone(const void* heldSrc);   // defined elsewhere (fn_00555f00)
};

// holder::clone() const  ->  return new holder(held);
extern "C" HolderClone* __fastcall fn_00555f70(HolderClone* self, int unusedEdx)
{
    return new HolderClone((const char*)self + 8);
}

// INFERRED: boost::any::holder<function<void(shared_ptr<Instance>)>>::clone() is `new holder(held)`.
// fn_006a0920 is operator new(size); fn_006343a0 is the holder copy constructor (held = this+8).
extern "C" void* __cdecl fn_006a0920(unsigned int size);
extern "C" void* __fastcall fn_006343a0(void* self, int unusedEdx, void* heldSrc);

extern "C" void* __fastcall fn_00634410(char* self, int unusedEdx)
{
    void* mem = fn_006a0920(0x28);
    if (!mem)
        return 0;
    return fn_006343a0(mem, 0, self + 8);
}
