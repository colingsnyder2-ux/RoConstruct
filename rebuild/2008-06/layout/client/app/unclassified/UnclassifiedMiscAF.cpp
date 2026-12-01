// 00557f50: explicit instantiation of the class the body at 00557f50 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <string>
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8tree/Instance.h"

template std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > >::GetSet> RBX::Reflection::PropDescriptor<class RBX::Instance,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > >::getset<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > (__thiscall RBX::Instance::*)(void)const>(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > (__thiscall RBX::Instance::*)(void)const, int);

extern "C" void* fn_006a0920(unsigned int size);

// INFERRED: 0x14-byte refcount-style control block; vtable at 0x819868, two counts at +4/+8, payload at +0xc.
struct CtrlBlock {
    virtual ~CtrlBlock() {}
    int uses;
    int weak;
    void* ptr;
    int pad; // INFERRED: size 0x14 requires it
};

struct Holder {
    CtrlBlock* block;
};

// INFERRED: unknown owner class, treated as a holder of one pointer
extern "C" Holder* __fastcall fn_0045b830(Holder* self, int unusedEdx, void* arg)
{
    self->block = 0;
    CtrlBlock* b = (CtrlBlock*)fn_006a0920(0x14);
    if (b) {
        b->uses = 1;
        b->weak = 1;
        b->ptr = arg;
    }
    self->block = b;
    return self;
}

// INFERRED: boost::signals::detail::signal_base_impl::empty() (named_slot_map at this+8):
// true when no slot is still connected. The iterator is a checked-iterator
// wrapper (0x1c bytes), laid out from the disassembly.
struct SlotConnection { char pad[8]; int connected; };
struct SlotNode { char pad[0xc]; SlotConnection* con; };

struct NamedSlotMapIterator {
    void* container;   // +0x00
    void* node;        // +0x04
    void* pad[2];
    void* slotsCont;   // +0x10
    void* slotsNode;   // +0x14
    void* pad2[2];
};

extern "C" NamedSlotMapIterator* __fastcall fn_00571380(void* map, int unusedEdx, NamedSlotMapIterator* out);
extern "C" NamedSlotMapIterator* __fastcall fn_005713b0(void* map, int unusedEdx, NamedSlotMapIterator* out);
extern "C" void __fastcall fn_0040aaa0(NamedSlotMapIterator* it, int unusedEdx);

extern "C" bool __fastcall fn_0056ab90(char* self, int unusedEdx)
{
    void* map = self + 8;
    NamedSlotMapIterator it;
    NamedSlotMapIterator endIt;
    fn_00571380(map, 0, &it);
    for (;;) {
        NamedSlotMapIterator* e = fn_005713b0(map, 0, &endIt);
        if (it.node == e->node)
            return true;
        SlotNode* n = (SlotNode*)it.slotsNode;
        if (n->con && n->con->connected != 0)
            return false;
        fn_0040aaa0(&it, 0);
    }
}

#include <new>

struct SlotList; // INFERRED: boost::signals connection_slot_pair std::list, sentinel head at +0, extra node pointer at +0x14

extern "C" void __fastcall fn_0056a870(SlotList* self, int unusedEdx); // list::clear

struct SlotList {
    void* head;      // +0x00 sentinel node
    int pad[4];
    void* extra;     // +0x14
    ~SlotList();
};

// INFERRED: std::list destructor; the SEH frame (state 0) in the original is not reproduced here
SlotList::~SlotList()
{
    fn_0056a870(this, 0);
    ::operator delete(extra);
    extra = 0;
    ::operator delete(head);
}

extern "C" void __fastcall fn_0056ac60(SlotList* self, int unusedEdx)
{
    self->~SlotList();
}

// INFERRED: the disassembly pushes four stack args and the caller cleans up
// (add esp,0x10) without loading ecx for the call, so fn_005a09d0 is declared
// __cdecl here rather than the __fastcall form suggested in the task.
extern "C" int __cdecl fn_005a09d0(int a1, int a2, int a3, int a4);

// INFERRED: unknown global at 0x94b7c8 (probably a vtable); the target stores its address.
extern "C" char g_0094b7c8[];

// INFERRED: this target's own name is unknown, so it uses the fn_<address> convention.
extern "C" void __cdecl fn_005a1220(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_005a09d0(a, b, c, *(int*)&zero);
        return;
    }
    *(int*)b = (int)g_0094b7c8;
}

extern "C" int __fastcall fn_004490c0(void* self, int unusedEdx, float a1);
extern "C" int __fastcall fn_00449060(void* self, int unusedEdx, float a1);
extern "C" int __fastcall fn_00448fd0(void* self, int unusedEdx, float a1);
extern "C" int __fastcall fn_00448f40(void* self, int unusedEdx, float a1);

// INFERRED: globals at fixed addresses
extern const char* g_defaultString;   // 0x9317fc
extern const float g_floatConst;      // 0x8163a4

// INFERRED: interface object with virtual at slot 3 (+0xc)
struct IDispatcher {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(void* obj, const std::string& s);
};
extern IDispatcher* g_dispatcher;     // 0x96d52c

extern "C" void __fastcall fn_004492d0(void* self, int unusedEdx, bool force)
{
    if (!force) {
        const std::string& cur = *reinterpret_cast<std::string*>(reinterpret_cast<char*>(self) + 0x158);
        if (!(cur != g_defaultString))
            return;
    }

    fn_004490c0(self, 0, g_floatConst);
    fn_00449060(self, 0, g_floatConst);
    fn_004490c0(self, 0, g_floatConst);
    fn_00448fd0(self, 0, g_floatConst);
    fn_00448f40(self, 0, g_floatConst);
    fn_00448fd0(self, 0, g_floatConst);

    std::string s(g_defaultString);
    void* sub = self ? reinterpret_cast<char*>(self) + 0x14 : 0;
    g_dispatcher->slot3(sub, s);
}

#include <stdlib.h>

// INFERRED: this is boost::shared_ptr<Script>::create-style code (Creatable<Instance>::create<Script>(arg)).
// It returns its hidden result pointer in eax.
extern "C" int __fastcall fn_0045f340(void* self, int unusedEdx, int a1);
// INFERRED: shared_ptr<Script>(Script*, Creatable<Instance>::Deleter) ctor; the Deleter is passed as one dword.
extern "C" void* __fastcall fn_0045c0f0(void* self, int unusedEdx, void* p, int deleter);

extern "C" void* fn_0045f730(void* result, int arg)
{
    // INFERRED: Deleter holds a bool flag, initially false
    int deleter = 0;
    void* mem = malloc(0x178);
    void* obj = 0;
    if (mem)
    {
        fn_0045f340(mem, 0, arg);
        obj = mem;
    }
    fn_0045c0f0(result, 0, obj, deleter);
    return result;
}
