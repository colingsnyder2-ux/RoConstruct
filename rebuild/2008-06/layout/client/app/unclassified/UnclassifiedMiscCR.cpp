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

// INFERRED: base with virtual dtor (vtable 0x80b730), derived owns a pointer at +0x18.
// Real BoundProp layout is not available.
struct PropBase {
    int pad[5];
    virtual ~PropBase() {}
};

struct BoundPropTextureId : PropBase {
    int* owned; // INFERRED: offset 0x18 (global 0x97b240 minus 0x97b228)
    ~BoundPropTextureId() { if (owned) delete owned; }
};

BoundPropTextureId prop_SkyRt;

extern "C" void __cdecl fn_007ffe50(void)
{
    prop_SkyRt.~BoundPropTextureId();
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

extern "C" void* fn_006a0920(unsigned int size);

struct Local_005fdcf0_Base {};
struct Local_005fdcf0_Obj : virtual public Local_005fdcf0_Base {};

typedef int (Local_005fdcf0_Obj::*Local_005fdcf0_GetFn)() const;
typedef void (Local_005fdcf0_Obj::*Local_005fdcf0_SetFn)(int);

struct Local_005fdcf0_GetSet {
    virtual bool isReadOnly() const = 0;
    virtual bool isWriteOnly() const = 0;
    virtual int getValue(const void*) const = 0;
    virtual void setValue(void*, const int&) const = 0;
};

struct Local_005fdcf0_GetSetImpl : public Local_005fdcf0_GetSet {
    Local_005fdcf0_GetFn get;
    Local_005fdcf0_SetFn set;

    Local_005fdcf0_GetSetImpl(Local_005fdcf0_GetFn g, Local_005fdcf0_SetFn s)
        : Local_005fdcf0_GetSet(), get(g), set(s) {}

    static void* operator new(unsigned int sz) { return fn_006a0920(sz); }
    static void operator delete(void*) {}

    virtual bool isReadOnly() const { return false; }
    virtual bool isWriteOnly() const { return false; }
    virtual int getValue(const void* o) const { return (((const Local_005fdcf0_Obj*)o)->*get)(); }
    virtual void setValue(void* o, const int& v) const { (((Local_005fdcf0_Obj*)o)->*set)(v); }
};

struct Local_005fdcf0_AutoPtr {
    Local_005fdcf0_GetSet* _Myptr;
    Local_005fdcf0_AutoPtr* set(Local_005fdcf0_GetSet* p) { _Myptr = p; return this; }
};

extern "C" Local_005fdcf0_AutoPtr* fn_005fdcf0(Local_005fdcf0_AutoPtr* __restrict out, Local_005fdcf0_GetFn get, Local_005fdcf0_SetFn set)
{
    int volatile dummy = 0;
    return out->set(new Local_005fdcf0_GetSetImpl(get, set));
}
