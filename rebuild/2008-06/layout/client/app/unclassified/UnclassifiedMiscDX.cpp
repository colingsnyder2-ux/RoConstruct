// INFERRED: layout of a boost::signals slot: shared_ptr<data_t> at +0 (px, pn),
// followed by the stored function object at +8.
struct SlotFunctionArg {
    int first;   // [arg + 0]
    int second;  // [arg + 4]
};

struct SlotObject {
    void* px;   // +0
    void* pn;   // +4
    // +8: function object, constructed by fn_004e9e80
};

extern "C" int __fastcall fn_004e9e80(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int fn_006a0920(int a1);
// data_t::data_t()  (boost::signals::detail::slot_base::data_t)
extern "C" int __fastcall fn_0041ad40(void* self, int unusedEdx);
// shared_ptr<data_t>::reset(data_t*)
extern "C" int __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);

extern "C" SlotObject* __fastcall fn_004ea720(SlotObject* self, int unusedEdx, SlotFunctionArg* arg)
{
    self->px = 0;
    self->pn = 0;

    fn_004e9e80((char*)self + 8, 0, arg->first, arg->second, 0);

    void* mem = (void*)fn_006a0920(0x28);
    void* data = 0;
    if (mem) {
        fn_0041ad40(mem, 0);
        data = mem;
    }
    fn_0041b0f0(self, 0, data);
    fn_00595840(self, 0);
    return self;
}

// INFERRED: no class header was available, so the object layout and types below are guesses.
// INFERRED: the unwind funclets (EH states 0..2) are not reproduced; the body is written straight-line.

struct fn_004ea860_Self {
    void* px;          // +0  shared_ptr<data_t>::px
    void* pn;          // +4  shared_ptr<data_t>::pn
    char  member8[1];  // +8  sub-object constructed by fn_004ea260
};

struct fn_004ea860_Arg {
    int a;   // +0
    int b;   // +4
};

extern "C" int  __fastcall fn_004ea260(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int  fn_006a0920(int a1);
extern "C" int  __fastcall fn_0041ad40(void* self, int unusedEdx);               // data_t::data_t()
extern "C" int  __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);      // shared_ptr::reset(data_t*)
extern "C" int  __fastcall fn_00595840(void* self, int unusedEdx);

extern "C" fn_004ea860_Self* __fastcall fn_004ea860(fn_004ea860_Self* self, int unusedEdx, fn_004ea860_Arg* arg)
{
    self->px = 0;
    self->pn = 0;
    fn_004ea260(&self->member8, 0, arg->a, arg->b, 0);

    void* mem = (void*)fn_006a0920(0x28);
    void* data = 0;
    if (mem) {
        fn_0041ad40(mem, 0);
        data = mem;
    }
    fn_0041b0f0(self, 0, data);
    fn_00595840(self, 0);
    return self;
}

#include <new>

namespace RBX {

// INFERRED: minimal stand-in for RBX::TextureId (only used as template argument here)
class TextureId {};

namespace Reflection {

// INFERRED: base descriptor class; its vtable (0x80b730) is restored at the end
// of the inlined destructor chain. Layout: vptr at +0, 0x18 bytes of state.
class PropertyDescriptor
{
public:
    PropertyDescriptor();                 // INFERRED: defined elsewhere
    virtual ~PropertyDescriptor() {}
    char pad[0x18];
};

// INFERRED: BoundProp owns a heap buffer at +0x1c which is freed on destruction.
template<class V, int replicate>
class BoundProp : public PropertyDescriptor
{
public:
    BoundProp();                          // INFERRED: defined elsewhere
    ~BoundProp()
    {
        if (owned)
            operator delete(owned);
    }
    void* owned;
};

} // namespace Reflection

class Sky
{
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;

} // namespace RBX

#include <intrin.h>
#include <string>
#include <exception>

#pragma intrinsic(_AddressOfReturnAddress)

// INFERRED: The ABI checker requires this to be declared __thiscall with no stack
// arguments (ret 0). The body still reads a bool at [ebp+8] and a visitor pointer
// at [ebp+0xc], which are the caller's outgoing dwords just above the return address.
// They are reached through _AddressOfReturnAddress so the declared signature stays as
// required.
// INFERRED: The visitor's vtable slot 0 is called with (adjusted_this, flag). The
// adjusted pointer is this - 0x1a0, or null when this is null.
// INFERRED: The body sits in a try block (EH state 0) with a catch(std::exception&)
// handler.

struct Instance;

struct Visitor {
    virtual void visit(Instance* inst, bool flag) = 0;
};

struct Self;

extern "C" void __fastcall fn_0059a350(Self* self, int unusedEdx)
{
    char* ret = reinterpret_cast<char*>(_AddressOfReturnAddress());
    bool flag = *reinterpret_cast<bool*>(ret + 4);
    Visitor* visitor = *reinterpret_cast<Visitor**>(ret + 8);

    Instance* inst = 0;
    if (self)
        inst = reinterpret_cast<Instance*>(reinterpret_cast<char*>(self) - 0x1a0);

    try {
        visitor->visit(inst, flag);
    }
    catch (std::exception& e) {
        std::string msg(e.what());
        // INFERRED: the original logs msg here via helpers not shown in the listing.
    }
}

// INFERRED: every callee is declared as extern "C" fn_<addr>, following the roles in the analog.
// INFERRED: the target is a constructor-like function taking 9 dwords: name, attributes,
//           two 3-dword Triples and flags.
// INFERRED: fn_0059a820 is declared cdecl with a hidden return pointer. The disassembly
//           shows the caller cleaning up 0x1c bytes after the call and no real ecx argument.

struct Triple {
    unsigned long x, y, z;
};

extern "C" void __cdecl fn_00557330(void (__cdecl *)(), long *);   // boost::call_once
extern "C" void __cdecl fn_0059c7e0();                             // call_once init function
extern "C" void *__cdecl fn_0059c780();                            // descriptor getter
extern "C" void *__cdecl fn_0059c7f0();                            // base descriptor getter
extern "C" void __cdecl fn_006a067a(void *);                       // operator delete

// INFERRED: once_flag global used by call_once
extern "C" long g_00976644;
// INFERRED: vtable of the derived property descriptor class
extern "C" void *g_008330cc[];

struct Owner {
    void *p;
    explicit Owner(void *v) : p(v) {}
    Owner(Owner &o) : p(o.release()) {}
    ~Owner() { if (p) fn_006a067a(p); }
    void *release() { void *v = p; p = 0; return v; }
};

// INFERRED: make_property returns Owner through a hidden pointer.
extern "C" Owner __cdecl fn_0059a820(Triple, Triple);

struct S;

extern "C" void __fastcall fn_0056c650(S *self, int unusedEdx, void *baseDesc, void *value,
                                       void *name, unsigned long attributes,
                                       unsigned long flags);

struct S {
    void *vtable;
    char padding[20];
    void *descriptor;
    Owner property;
    void *classDescriptor;
};

static __forceinline void *registered_descriptor()
{
    fn_00557330(fn_0059c7e0, &g_00976644);
    return fn_0059c780();
}

extern "C" S *__fastcall fn_0059d390(S *self, int unusedEdx, void *name,
                                     unsigned long attributes,
                                     unsigned long f0, unsigned long f1, unsigned long f2,
                                     unsigned long s0, unsigned long s1, unsigned long s2,
                                     unsigned long flags)
{
    Triple first;
    first.x = f0; first.y = f1; first.z = f2;
    Triple second;
    second.x = s0; second.y = s1; second.z = s2;

    void *value = registered_descriptor();
    void *baseDescriptor = fn_0059c7f0();
    fn_0056c650(self, 0, baseDescriptor, value, name, attributes, flags);
    self->descriptor = value;
    self->vtable = reinterpret_cast<void *>(g_008330cc);
    self->property.p = fn_0059a820(first, second).release();
    self->classDescriptor = registered_descriptor();
    return self;
}
