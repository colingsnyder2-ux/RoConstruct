// INFERRED: no class headers were available. Everything below is reconstructed from the disassembly alone.
// INFERRED: argument types, the fn_00636a10 signature and the base constructor arguments are guesses.
// INFERRED: the original has an auto_ptr temporary with unwind (SEH) state, which is not reproduced.
#include <new>

struct PropImpl {
    void* vtbl;     // vtable g_008482f8
    void* owner;    // +4
    int   a;        // +8
    int   pad;      // +0xc (left uninitialised in the original)
    int   b;        // +0x10
    int   c;        // +0x14
};

struct BoolPropertyDescriptor {
    void*     vtbl;       // vtable g_0080bc18
    char      base[0x14]; // set up by the base constructor
    PropImpl* impl;       // +0x18
};

// INFERRED: unknown globals are the two vtables
extern "C" char g_0080bc18[];
extern "C" char g_008482f8[];

extern "C" int  __stdcall fn_00636a10(int name, int category);
extern "C" void __fastcall fn_0040a290(BoolPropertyDescriptor* self, int unusedEdx,
                                       int classDesc, int zero, int autoPtrArg);
extern "C" int  fn_006a0920(int a1);

extern "C" BoolPropertyDescriptor* __fastcall fn_006373a0(BoolPropertyDescriptor* self, int unusedEdx,
                                                           int arg1, int arg2, int arg3,
                                                           int arg4, int arg5, int arg6)
{
    int desc = fn_00636a10(arg1, arg2);
    fn_0040a290(self, 0, desc, 0, arg6);
    self->vtbl = g_0080bc18;

    PropImpl* p = (PropImpl*)fn_006a0920(0x18);
    if (p) {
        p->vtbl  = g_008482f8;
        p->owner = self;
        p->a     = arg1;
        p->b     = arg2;
        p->c     = arg3;
    }

    PropImpl* old = self->impl;
    if (p != old && old)
        ::operator delete(old);
    self->impl = p;
    return self;
}

// INFERRED: all types are guesses, since no class headers were available. This does not model the
// auto_ptr temporaries or EH states of the original; it only reproduces the visible calls, stores and control flow.


extern "C" int fn_006a0920(int a1);                // operator new
// INFERRED: callee pops its two args (no add esp after the call), so stdcall.
extern "C" void* __stdcall fn_00636b50(const char* a, const char* b);
extern "C" void __fastcall fn_00563c60(void* self, int unusedEdx, void* classDesc,
                                       int autoPtrNull, int arg6); // TypedPropertyDescriptor<int> ctor

// INFERRED: vtable symbols, addresses unknown in the relinked exe.
extern "C" char g_00848bb4[];   // property descriptor vtable
extern "C" char g_0084830c[];   // accessor vtable

struct AccessorObj {
    void* vtbl;     // +0x00
    void* owner;    // +0x04
    int   a;        // +0x08
    int   pad;      // +0x0c (not written by this function)
    int   b;        // +0x10
    int   c;        // +0x14
};

struct PropDesc {
    void*        vtbl;      // +0x00
    char         base[0x14];
    AccessorObj* accessor;  // +0x18
};

extern "C" PropDesc* __fastcall fn_00637470(PropDesc* self, int unusedEdx,
                                            const char* name, const char* category,
                                            int arg3, int arg4, int arg5, int arg6)
{
    fn_00563c60(self, 0, fn_00636b50(name, category), 0, arg6);
    self->vtbl = (void*)g_00848bb4;

    AccessorObj* p = (AccessorObj*)fn_006a0920(0x18);
    AccessorObj* n;
    if (p) {
        p->vtbl = (void*)g_0084830c;
        p->owner = self;
        p->a = arg3;
        p->b = arg4;
        p->c = arg5;
        n = p;
    } else {
        n = 0;
    }

    AccessorObj* old = self->accessor;
    if (n != old) {
        if (old)
            ::operator delete(old);
    }
    self->accessor = n;
    return self;
}

// INFERRED: all type layouts below are reconstructed from the disassembly only.

struct ClassDescriptor;

// INFERRED: one-dword temporary with a destructor (it is registered for unwinding in the original).
struct PropAttr {
    int v;
    PropAttr() : v(0) {}
    ~PropAttr() {}
};

struct GetSetImpl {
    void* vtbl;     // +0x00
    void* owner;    // +0x04
    int   a;        // +0x08
    int   pad;      // +0x0c (not written by the original)
    int   b;        // +0x10
    int   c;        // +0x14
};

struct Vec3PropDesc {
    void*       vtbl;       // +0x00
    char        base[0x14]; // +0x04 .. +0x17, initialised by the base constructor
    GetSetImpl* impl;       // +0x18
};

// INFERRED: unknown globals (vtables) referenced by address in the original.
extern "C" char g_00845ce4[];   // vtable of the derived property descriptor
extern "C" char g_00848334[];   // vtable of the getter/setter impl

extern "C" ClassDescriptor* fn_00636dd0(void);
extern "C" Vec3PropDesc* __fastcall fn_0059a4b0(Vec3PropDesc* self, int unusedEdx,
                                                ClassDescriptor* cd, const char* name,
                                                const char* category, PropAttr attr, int arg6);
extern "C" int fn_006a0920(int a1);

extern "C" Vec3PropDesc* __fastcall fn_00637610(Vec3PropDesc* self, int unusedEdx,
                                                const char* name, const char* category,
                                                int getter, int setter, int arg5, int arg6)
{
    // INFERRED: argument roles (getter/setter/etc.) are guesses.
    fn_0059a4b0(self, 0, fn_00636dd0(), name, category, PropAttr(), arg6);
    self->vtbl = (void*)g_00845ce4;

    GetSetImpl* p = (GetSetImpl*)fn_006a0920(0x18);
    GetSetImpl* n;
    if (p) {
        p->vtbl  = (void*)g_00848334;
        p->owner = self;
        p->a     = getter;
        p->b     = setter;
        p->c     = arg5;
        n = p;
    } else {
        n = 0;
    }

    GetSetImpl* old = self->impl;
    if (n != old && old) {
        ::operator delete(old);
    }
    self->impl = n;
    return self;
}

extern "C" int __fastcall fn_0040a1c0(void* self, int unusedEdx, int a1, int a2, int a3);

// INFERRED: layout from disassembly; vector of dwords at +0x10/+0x14, iteration-state pointer at +0x1c
struct IterState {
    unsigned index;
    unsigned count;
    void* saved;
};

struct Obj40a530 {
    char pad0[0x10];
    int* begin;
    int* end;
    char pad18[4];
    IterState* iter;
};

extern "C" void __fastcall fn_0040a530(Obj40a530* self, int unusedEdx, int a1, int a2)
{
    IterState st;
    st.index = 0;
    st.count = (unsigned)(self->end - self->begin);
    st.saved = self->iter;
    self->iter = &st;
    if (st.count != 0) {
        do {
            fn_0040a1c0(self, 0, a1, a2, self->begin[st.index]);
            ++st.index;
        } while (st.index < st.count);
    }
    self->iter = (IterState*)st.saved;
}

extern "C" char g_0080ba94[];
extern "C" char g_0080baa4[];
extern "C" char g_0080bab4[];
extern "C" char g_0080bac4[];
extern "C" char g_0080bad4[];
extern "C" char g_0080bae4[];
extern "C" char g_0080baf4[];
extern "C" char g_0080bafc[];
extern "C" char g_0080bb04[];
extern "C" char g_0080bb14[];

// INFERRED: object with vtable-like pointer slots at 0x00,0x10,0x14,0x20,0x24,0x44,0x64,0x84,0xa4,0xc4;
// file-local layout, matches the server-verified analog.
struct Local_0040a6c0 {
    char pad0[0x10];
    void* p10;
    void* p14;
    char pad18[0x8];
    void* p20;
    void* p24;
    char pad28[0x1c];
    void* p44;
    char pad48[0x1c];
    void* p64;
    char pad68[0x1c];
    void* p84;
    char pad88[0x1c];
    void* pa4;
    char pada8[0x1c];
    void* pc4;
};

// INFERRED: original is __thiscall (ecx = this) but the target ends in a plain jmp with no stack args;
// __fastcall self-in-ecx is the cdecl-compatible form the checker requires.
extern "C" void fn_0040a0e0();
extern "C" int g_0096c39c;

extern "C" void __cdecl fn_0040a6c0(Local_0040a6c0* self)
{
    *(void**)self = (void*)(unsigned)g_0080bb14;
    self->p10 = (void*)(unsigned)g_0080bb04;
    self->p14 = (void*)(unsigned)g_0080bafc;
    self->p20 = (void*)(unsigned)g_0080baf4;
    self->p24 = (void*)(unsigned)g_0080bae4;
    self->p44 = (void*)(unsigned)g_0080bad4;
    self->p64 = (void*)(unsigned)g_0080bac4;
    self->p84 = (void*)(unsigned)g_0080bab4;
    self->pa4 = (void*)(unsigned)g_0080baa4;
    self->pc4 = (void*)(unsigned)g_0080ba94;
    g_0096c39c = 0;
    fn_0040a0e0();
}

// Reconstruction of boost::signal1<void, shared_ptr<Instance>, ...>::connect(const slot_type&, connect_position).
// No native headers were available to include, so this file uses file-local layout structs.
// The stack layout could not be fully resolved from the disassembly, so several parts are guesses (marked INFERRED).

// INFERRED: layout of the slot's shared data block (data_t); +0x1c -> object with a flag at +8.
struct SlotActiveInfo {
    int pad0;
    int pad1;
    int connectedFlag;      // +8
};
struct SlotData {
    char pad[0x1c];
    SlotActiveInfo* active; // +0x1c
};
// INFERRED: slot = slot_base (shared_ptr<data_t>) followed by the boost::function at +8
struct SlotType {
    SlotData* data;         // +0
    void* dataCount;        // +4
    int function;           // +8: boost::function<void(shared_ptr<Instance>)>
};
// INFERRED: result connection written at +4/+8/+0xc of the first stack argument
struct ConnectionRet {
    int pad;
    void* px;
    void* pn;
    bool controlling;
};
// INFERRED: signal object whose first member is the impl pointer
struct SignalImpl;
struct SignalType {
    SignalImpl* impl;
};

struct SharedPtrPair {
    void* px;
    void* pn;
};
struct AnyHolder {          // boost::any
    void* content;
};
struct StoredGroup {        // INFERRED: 3 dwords zeroed (group_key: enum + optional<int>)
    int a;
    int b;
    int c;
};

// boost::any::any(const boost::function<void(float,float)>&) in the symbol; used here for the slot function
extern "C" AnyHolder* __fastcall fn_0048e110(AnyHolder* self, int unusedEdx, void* function);
// slot_base::get_data() const -> shared_ptr<data_t>
extern "C" SharedPtrPair* __fastcall fn_004915b0(SlotType* self, int unusedEdx, SharedPtrPair* ret);
// signal_base_impl::connect_slot(...)
extern "C" void __fastcall fn_0056a900(SignalImpl* self, int unusedEdx, ConnectionRet* ret,
                                       void* groupArg, StoredGroup* group);

extern "C" ConnectionRet* __fastcall fn_0048e170(SignalType* self, int unusedEdx,
                                                 ConnectionRet* ret, SlotType* in_slot, int at)
{
    // if (!in_slot.is_active()) return connection();
    SlotActiveInfo* a = in_slot->data->active;
    if (a == 0 || a->connectedFlag == 0) {
        ret->px = 0;
        ret->pn = 0;
        ret->controlling = false;
        return ret;
    }

    AnyHolder slotFunction;
    fn_0048e110(&slotFunction, 0, &in_slot->function);

    SharedPtrPair data;
    fn_004915b0(in_slot, 0, &data);

    StoredGroup group;
    group.a = 0;
    group.b = 0;
    group.c = 0;

    fn_0056a900(self->impl, 0, ret, &in_slot, &group);
    // temporaries (shared_ptr<data_t> release, any delete) are destroyed here by the compiler
    return ret;
}
