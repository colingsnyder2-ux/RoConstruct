// 00638f80: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<void> (signal path: caller 00639dc0) over the byte-identical [('ctor', 'functionN', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"
#include "G3D/Color3.h"

typedef RBX::Reflection::SignalDescImpl<1,void (G3D::Color3)>::GenericSlotAdapter F;
template boost::function1<void, G3D::Color3, std::allocator<void> >::function1(F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);

#include <exception>


// INFERRED: two-dword by-value argument pair
struct EventArgs {
    int a;
    int b;
};

struct EventTarget;

// INFERRED: arg3 has a vtable whose slot 0 takes (adjusted this, EventArgs by value)
struct EventSlot {
    virtual void invoke(EventTarget* target, EventArgs args) = 0;
};

// INFERRED: this is a secondary base at offset 0xc4 of the owner; null-preserving adjust
extern "C" void __fastcall fn_0040a1c0(char* self, int unusedEdx, int arg1, int arg2, EventSlot* slot)
{
    EventTarget* target = self ? (EventTarget*)(self - 0xc4) : 0;
    EventArgs args;
    args.a = arg1;
    args.b = arg2;
    try {
        slot->invoke(target, args);
    } catch (std::exception& e) {
        std::string msg(e.what());
        boost::shared_ptr<RBX::StandardOut> out = RBX::StandardOut::singleton();
        out->print(RBX::MESSAGE_WARNING, "Exception caught in onEvent. %s", msg.c_str());
    }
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

#include <typeinfo>

// INFERRED: minimal boost::any layout (boost 1.34 style); vtable slot 1 = type(), held value at +8 (double alignment)
namespace boost {


template double* any_cast<double>(any*);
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

// INFERRED: this looks like a boost::function functor manager for an 8-byte,
// trivially copyable functor stored in the function buffer.
// op 0 = clone, 1 = destroy (no-op), 2 = check type, 3 = get type.

// INFERRED: the type_info object at 0x00940b90 is referenced as an external symbol.
extern "C" const std::type_info ti_00940b90;

struct fn_buf_004d77b0 {
    union {
        struct {
            unsigned int a;
            unsigned int b;
        } data;
        const std::type_info* type;
        const void* obj_ptr;
    };
};

extern "C" void fn_004d77b0(const fn_buf_004d77b0* in, fn_buf_004d77b0* out, int op)
{
    if (op == 3) {
        out->type = &ti_00940b90;
        return;
    }
    if (op == 0) {
        if (out) {
            out->data.a = in->data.a;
            out->data.b = in->data.b;
        }
        return;
    }
    if (op == 1)
        return;
    // check type
    bool same = (*out->type == ti_00940b90);
    out->obj_ptr = same ? (const void*)in : (const void*)0;
}

#include <new>

// INFERRED: this is a boost::function functor manager for an 8-byte functor
// stored in-place in the function buffer. typeid(F) is at 0x940c30 in the original.
struct Functor8 {
    int a;
    int b;
};

union FunctionBuffer {
    const std::type_info* type;
    const void* obj_ptr;
    Functor8 data;
};

extern "C" void fn_004d7810(const FunctionBuffer* in, FunctionBuffer* out, int op)
{
    if (op == 3) {
        // get_functor_type_tag
        out->type = &typeid(Functor8);
        return;
    }
    if (op == 0) {
        // clone_functor_tag
        new (&out->data) Functor8(in->data);
        return;
    }
    if (op == 1) {
        // INFERRED: trivially destructible functor, nothing to do
        return;
    }
    // check_functor_type_tag
    if (*out->type == typeid(Functor8))
        out->obj_ptr = in;
    else
        out->obj_ptr = 0;
}

// INFERRED: no class header was available, so this is the constructor of a ViewBase-derived
// class. Types are minimal local stand-ins and unknown callees use the fn_<addr> convention.
#include <intrin.h>

struct SpCountedBase {
    virtual void dispose() = 0;   // vtbl[0]
    virtual void destroy() = 0;   // vtbl[1]
    int use_count;                // +4
    int weak_count;               // +8
};

struct IDeletable {
    virtual void* scalarDelete(int flags) = 0;
};

typedef void (__fastcall *SceneInitFn)(void* self, int edx, float a, float b, int c, float d);

struct NativeView {
    void* vtbl;                   // +0x00
    char* obj4;                   // +0x04
    void** scene;                 // +0x08
    void** textureMgr;            // +0x0c
    void* materialFactory;        // +0x10
    char pad14[0x1c - 0x14];
    char conn1[0x14];             // +0x1c scoped_connection
    char conn2[0x14];             // +0x30 scoped_connection
    char pad44[4];
    unsigned char flag48;         // +0x48
};

extern "C" {
    extern char vtbl_00826c70[];
    extern char vtbl_00826b64[];
    extern char vtbl_00819cd8[];
    extern char signalDesc_0097a88c[];
    extern char signalDesc_00973e40[];

    int  fn_006a0920(int size);                      // operator new
    void fn_006a067a(void* p);                       // operator delete
    void* __fastcall fn_004d8a20(void* self, int edx, void* px, SpCountedBase* pn);   // ViewBase ctor
    void* __fastcall fn_007aae40(void* self, int edx);                                // RenderScene ctor
    void* __fastcall fn_0047e400(void* self, int edx, unsigned size);                 // TextureManager ctor
    void  __fastcall fn_0045c680(void* self, int edx);                                // Table::freeMemory
    int   __fastcall fn_004f0920(void* self, int edx, int a1);
    void  __fastcall fn_004d7460(void* self, int edx);                                // ~MaterialFactory
    int   __fastcall fn_004b3870(void* self, int edx);
    int   __fastcall fn_004d9610(void* self, int edx, int a1);
    int   __fastcall fn_004d8390(void* self, int edx, int a1, int a2, int a3, int a4);
    int   __fastcall fn_004d7c00(void* self, int edx, int a1, int a2);
    int   __fastcall fn_004d96b0(void* self, int edx, int a1);
    void* __fastcall fn_00595540(void* self, int edx, void* conn);                    // scoped_connection::operator=
    void  __fastcall fn_00595370(void* self, int edx);                                // ~connection
    void  __fastcall fn_0049f710(void* self, int edx);                                // ~slot
    int   __fastcall fn_004a3340(void* self, int edx, int a1, int a2, int a3, int a4);// TSignalDesc::connect

    void* __fastcall fn_004d9990(NativeView* self, int unusedEdx, void* dmPx, SpCountedBase* dmPn);
}

struct SlotBinder {
    int target;
    void* owner;
};

extern "C" void* __fastcall fn_004d9990(NativeView* self, int unusedEdx, void* dmPx, SpCountedBase* dmPn)
{
    if (dmPn)
        _InterlockedExchangeAdd((volatile long*)&dmPn->use_count, 1);
    fn_004d8a20(self, 0, dmPx, dmPn);

    self->vtbl = vtbl_00826c70;
    self->flag48 = 0;

    // render scene
    {
        void* mem = (void*)fn_006a0920(0x590);
        void** scene = mem ? (void**)fn_007aae40(mem, 0) : 0;
        void** old = self->scene;
        if (scene != old && old) {
            typedef void (__fastcall *DelFn)(void*, int, int);
            ((DelFn)(*(void***)old)[0])(old, 0, 1);
        }
        self->scene = scene;
    }

    // texture manager
    {
        void* mem = (void*)fn_006a0920(0x18);
        void** tm = mem ? (void**)fn_0047e400(mem, 0, 0xa00000) : 0;
        void** old = self->textureMgr;
        if (tm != old && old) {
            *(void**)old = vtbl_00819cd8;
            fn_0045c680(old, 0);
            fn_006a067a(old);
        }
        self->textureMgr = tm;
    }

    // small object referencing the scene
    {
        void** mem = (void**)fn_006a0920(8);
        void** obj = 0;
        if (mem) {
            mem[1] = self->scene;
            mem[0] = vtbl_00826b64;
            obj = mem;
        }
        char* old = self->obj4;
        if ((char*)obj != old && old) {
            typedef void (__fastcall *DelFn)(void*, int, int);
            ((DelFn)(*(void***)old)[6])(old, 0, 1);
        }
        self->obj4 = (char*)obj;
    }

    // material factory
    {
        void* mem = (void*)fn_006a0920(0x10);
        void* mf = mem ? (void*)fn_004f0920(mem, 0, (int)self->textureMgr) : 0;
        void* old = self->materialFactory;
        if (mf != old && old) {
            fn_004d7460(old, 0);
            fn_006a067a(old);
        }
        self->materialFactory = mf;
    }

    // scene init (virtual slot 2)
    {
        void** scene = self->scene;
        SceneInitFn fn = (SceneInitFn)(*(void***)scene)[2];
        fn(scene, 0, 0.0f, 0.0f, 0, 0.0f);
    }

    // first connection
    int edi = dmPx ? fn_004b3870(dmPx, 0) : 0;
    {
        SlotBinder binder;
        char slot[0x14];
        char conn[0x10];
        binder.target = 0x4db600;
        binder.owner = self;
        fn_004d9610(slot, 0, (int)&binder);
        int sigObj = edi ? edi + 0x14 : 0;
        int c = fn_004d8390(signalDesc_0097a88c, 0, (int)conn, sigObj, (int)slot, 10);
        fn_00595540(self->conn1, 0, (void*)c);
        fn_00595370(conn, 0);
        fn_0049f710(slot, 0);
    }

    // second connection
    {
        int dm204 = *(int*)((char*)dmPx + 0x204);
        fn_004d7c00((void*)dm204, 0, 0x4db5f0, (int)self);

        SlotBinder binder;
        char slot[0x14];
        char conn[0x10];
        binder.target = 0x4db5f0;
        binder.owner = self;
        fn_004d96b0(slot, 0, (int)&binder);
        int p = *(int*)((char*)dmPx + 0x204);
        int sigObj = p ? p + 0x14 : 0;
        int c = fn_004a3340(signalDesc_00973e40, 0, (int)conn, sigObj, (int)slot, 10);
        fn_00595540(self->conn2, 0, (void*)c);
        fn_00595370(conn, 0);
        fn_0049f710(slot, 0);
    }

    // release the by-value shared_ptr argument
    if (dmPn) {
        if (_InterlockedExchangeAdd((volatile long*)&dmPn->use_count, -1) == 1) {
            dmPn->dispose();
            if (_InterlockedExchangeAdd((volatile long*)&dmPn->weak_count, -1) == 1)
                dmPn->destroy();
        }
    }
    return self;
}
