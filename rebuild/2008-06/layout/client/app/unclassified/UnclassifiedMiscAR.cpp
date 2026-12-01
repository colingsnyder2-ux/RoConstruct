extern "C" char g_0083d4c0[];   // INFERRED: unnamed global at 0x0083d4c0 in the original
extern "C" char g_0083d4c8[];   // INFERRED: unnamed global at 0x0083d4c8 in the original
extern "C" char g_0083d4d8[];   // INFERRED: unnamed global at 0x0083d4d8 in the original
extern "C" char g_0083d4e8[];   // INFERRED: unnamed global at 0x0083d4e8 in the original
extern "C" char g_0083d4f8[];   // INFERRED: unnamed global at 0x0083d4f8 in the original
extern "C" char g_0083d508[];   // INFERRED: unnamed global at 0x0083d508 in the original
extern "C" char g_0083d518[];   // INFERRED: unnamed global at 0x0083d518 in the original
extern "C" char g_0083d528[];   // INFERRED: unnamed global at 0x0083d528 in the original
extern "C" char g_0083d530[];   // INFERRED: unnamed global at 0x0083d530 in the original
extern "C" char g_0083d538[];   // INFERRED: unnamed global at 0x0083d538 in the original
extern "C" char g_0083d544[];   // INFERRED: unnamed global at 0x0083d544 in the original
#include <string>

// INFERRED: no class header was found for this type, so a file-local layout type is used.
struct Local_005d8740 {
    char pad[0x13c + 0x18];
};

extern "C" void __fastcall fn_00409960(void* self, int unusedEdx); // NonFactoryProduct<Instance> ctor
extern "C" int fn_006a0920(int a1);
extern "C" void __fastcall fn_0055af90(void* self, int unusedEdx, const std::string* name); // Instance::setName

extern "C" Local_005d8740* __fastcall fn_005d8740(Local_005d8740* self, int unusedEdx)
{
    char* p = reinterpret_cast<char*>(self);
    fn_00409960(self, 0);
    *(unsigned*)(p + 0x00) = ((int)&g_0083d544);
    *(unsigned*)(p + 0x10) = ((int)&g_0083d538);
    *(unsigned*)(p + 0x14) = ((int)&g_0083d530);
    *(unsigned*)(p + 0x20) = ((int)&g_0083d528);
    *(unsigned*)(p + 0x24) = ((int)&g_0083d518);
    *(unsigned*)(p + 0x44) = ((int)&g_0083d508);
    *(unsigned*)(p + 0x64) = ((int)&g_0083d4f8);
    *(unsigned*)(p + 0x84) = ((int)&g_0083d4e8);
    *(unsigned*)(p + 0xa4) = ((int)&g_0083d4d8);
    *(unsigned*)(p + 0xc4) = ((int)&g_0083d4c8);
    *(unsigned*)(p + 0x130) = ((int)&g_0083d4c0);
    *(unsigned*)(p + 0x134) = 0;
    *(unsigned*)(p + 0x138) = 0;

    unsigned* list = (unsigned*)(p + 0x13c);
    unsigned* node = (unsigned*)fn_006a0920(4);
    if (node)
        *node = (unsigned)list;
    else
        node = 0;
    list[0] = (unsigned)node;
    list[3] = 0;
    list[4] = 0;
    list[5] = 0;

    {
        std::string name("FilteredSelection");
        fn_0055af90(self, 0, &name);
    }
    return self;
}

// INFERRED: PropDescriptor constructor (12-byte MFPs, auto_ptr<GetSet> return from getset);
// no real header is included to avoid inlining TypedPropertyDescriptor<T> ctor.
void __cdecl operator delete(void*) throw();
extern "C" char g_0083d654[];
extern "C" void* __cdecl fn_005c0860(void);

struct Local_005da7e0_Mfp {
    int a, b, c;
};

struct Local_005da7e0_Ref {
    int* _Ref;
    explicit Local_005da7e0_Ref(int* p) : _Ref(p) {}
};

struct Local_005da7e0_AutoPtr {
    int* _Myptr;
    explicit Local_005da7e0_AutoPtr(int* p = 0) throw() : _Myptr(p) {}
    Local_005da7e0_AutoPtr(Local_005da7e0_AutoPtr& r) throw() : _Myptr(r._Myptr) { r._Myptr = 0; }
    Local_005da7e0_AutoPtr(Local_005da7e0_Ref r) throw() : _Myptr(r._Ref) {}
    operator Local_005da7e0_Ref() throw() {
        int* p = _Myptr;
        _Myptr = 0;
        return Local_005da7e0_Ref(p);
    }
    ~Local_005da7e0_AutoPtr() {
        if (_Myptr != 0)
            delete _Myptr;
    }
};

// INFERRED: non-POD return prevents extern "C" in MSVC (C2526); C++ __cdecl matches hidden-ret ABI.
Local_005da7e0_AutoPtr __cdecl fn_005d8230(Local_005da7e0_Mfp getter, Local_005da7e0_Mfp setter);

struct Local_005da7e0_Base {
    void init(void* cd, const char* name, const char* category,
        Local_005da7e0_AutoPtr gs, int flags);
};

extern "C" void* __fastcall fn_005da7e0(
    Local_005da7e0_Base* self, int unusedEdx,
    const char* name, const char* category,
    Local_005da7e0_Mfp getter, Local_005da7e0_Mfp setter,
    int flags)
{
    self->init(fn_005c0860(), name, category, fn_005d8230(getter, setter), flags);
    *(void**)self = g_0083d654;
    return self;
}

extern "C" char g_0080ad94[];   // INFERRED: unnamed global at 0x0080ad94 in the original
extern "C" char g_0080f0d0[];   // INFERRED: unnamed global at 0x0080f0d0 in the original
extern "C" char g_008135d0[];   // INFERRED: unnamed global at 0x008135d0 in the original
extern "C" char g_0081cbd8[];   // INFERRED: unnamed global at 0x0081cbd8 in the original
extern "C" char g_00844994[];   // INFERRED: unnamed global at 0x00844994 in the original
extern "C" char g_00853cc0[];   // INFERRED: unnamed global at 0x00853cc0 in the original
extern "C" char g_00853cc4[];   // INFERRED: unnamed global at 0x00853cc4 in the original
extern "C" char g_00853cc8[];   // INFERRED: unnamed global at 0x00853cc8 in the original
extern "C" char g_00853ccc[];   // INFERRED: unnamed global at 0x00853ccc in the original
extern "C" char g_00853cd0[];   // INFERRED: unnamed global at 0x00853cd0 in the original
extern "C" char g_00853cd4[];   // INFERRED: unnamed global at 0x00853cd4 in the original
extern "C" char g_00853cd8[];   // INFERRED: unnamed global at 0x00853cd8 in the original
extern "C" char g_00853cdc[];   // INFERRED: unnamed global at 0x00853cdc in the original
extern "C" char g_00853ce0[];   // INFERRED: unnamed global at 0x00853ce0 in the original
extern "C" char g_00853ce4[];   // INFERRED: unnamed global at 0x00853ce4 in the original
extern "C" char g_00853ce8[];   // INFERRED: unnamed global at 0x00853ce8 in the original
extern "C" char g_00853cec[];   // INFERRED: unnamed global at 0x00853cec in the original
extern "C" char g_00853cf0[];   // INFERRED: unnamed global at 0x00853cf0 in the original
extern "C" char g_00853cf4[];   // INFERRED: unnamed global at 0x00853cf4 in the original
extern "C" char g_00853cf8[];   // INFERRED: unnamed global at 0x00853cf8 in the original
extern "C" char g_00853cfc[];   // INFERRED: unnamed global at 0x00853cfc in the original
extern "C" char g_00853d00[];   // INFERRED: unnamed global at 0x00853d00 in the original
extern "C" char g_00853d04[];   // INFERRED: unnamed global at 0x00853d04 in the original
extern "C" char g_00853d0c[];   // INFERRED: unnamed global at 0x00853d0c in the original
extern "C" char g_00853d10[];   // INFERRED: unnamed global at 0x00853d10 in the original
extern "C" char g_00853d14[];   // INFERRED: unnamed global at 0x00853d14 in the original
extern "C" char g_00853d18[];   // INFERRED: unnamed global at 0x00853d18 in the original
extern "C" char g_00853d1c[];   // INFERRED: unnamed global at 0x00853d1c in the original
extern "C" char g_00853d20[];   // INFERRED: unnamed global at 0x00853d20 in the original
extern "C" char g_00853d24[];   // INFERRED: unnamed global at 0x00853d24 in the original
extern "C" char g_00853d28[];   // INFERRED: unnamed global at 0x00853d28 in the original
extern "C" char g_00853d2c[];   // INFERRED: unnamed global at 0x00853d2c in the original
extern "C" char g_00853d30[];   // INFERRED: unnamed global at 0x00853d30 in the original
extern "C" char g_00853d34[];   // INFERRED: unnamed global at 0x00853d34 in the original
extern "C" char g_00853d3c[];   // INFERRED: unnamed global at 0x00853d3c in the original
extern "C" char g_00853d40[];   // INFERRED: unnamed global at 0x00853d40 in the original
extern "C" char g_00853d44[];   // INFERRED: unnamed global at 0x00853d44 in the original
extern "C" char g_00853d48[];   // INFERRED: unnamed global at 0x00853d48 in the original
extern "C" char g_00853d50[];   // INFERRED: unnamed global at 0x00853d50 in the original
extern "C" char g_00853d54[];   // INFERRED: unnamed global at 0x00853d54 in the original

extern "C" int fn_006cf860(int a1, int a2, int a3);

// INFERRED: global flag at ((int)&g_0097e174) guards one-time initialization
extern "C" int g_0097e174;

extern "C" void fn_006d0740(void)
{
    if (*(int*)((int)&g_0097e174) != 0)
        return;

    fn_006cf860(((int)&g_00853d50), ((int)&g_00853d54), 0);
    fn_006cf860(((int)&g_00853d44), ((int)&g_00853d48), 0);
    fn_006cf860(((int)&g_00853d3c), ((int)&g_00853d40), 0);
    fn_006cf860(((int)&g_00853d30), ((int)&g_00853d34), 0);
    fn_006cf860(((int)&g_008135d0), ((int)&g_00853d2c), 0);
    fn_006cf860(((int)&g_00853d24), ((int)&g_00853d28), 0);
    fn_006cf860(((int)&g_00853d1c), ((int)&g_00853d20), 0);
    fn_006cf860(((int)&g_00853d18), ((int)&g_0080ad94), 0);
    fn_006cf860(((int)&g_00853d10), ((int)&g_00853d14), 0);
    fn_006cf860(((int)&g_00853d0c), ((int)&g_0080f0d0), 0);
    fn_006cf860(((int)&g_00853d00), ((int)&g_00853d04), 0);
    fn_006cf860(((int)&g_00853cf8), ((int)&g_00853cfc), 1);
    fn_006cf860(((int)&g_00853cf0), ((int)&g_00853cf4), 1);
    fn_006cf860(((int)&g_00853ce8), ((int)&g_00853cec), 1);
    fn_006cf860(((int)&g_00853ce0), ((int)&g_00853ce4), 1);
    fn_006cf860(((int)&g_00853cd8), ((int)&g_00853cdc), 1);
    fn_006cf860(((int)&g_00853cd4), ((int)&g_0081cbd8), 1);
    fn_006cf860(((int)&g_00853ccc), ((int)&g_00853cd0), 1);
    fn_006cf860(((int)&g_00853cc4), ((int)&g_00853cc8), 1);
    fn_006cf860(((int)&g_00844994), ((int)&g_00853cc0), 1);
}

// INFERRED: 12-byte pointer-to-member representation (fn, this-adjust, vbtable index)
// passed by value for the getter and the setter.
struct MemFnRep {
    void* fn;
    int adj;
    int vbIndex;
};

// INFERRED: accessor code addresses in the original exe (never called here, only referenced).
extern "C" void fn_005d8b10(void);
extern "C" void fn_005dc600(void);

extern "C" int __fastcall fn_005da4e0(void* self, int unusedEdx, const char* name, const char* category,
                                      MemFnRep getter, MemFnRep setter, int flag);

namespace RBX {

// INFERRED: property descriptor object constructed in place; layout unknown.
struct PropTorsoDesc {
    char storage[64];
    __forceinline PropTorsoDesc() {
        MemFnRep getter = { (void*)&fn_005d8b10, (int)0xfffffeb4, 0 };
        MemFnRep setter = { (void*)&fn_005dc600, (int)0xfffffeb4, 0 };
        fn_005da4e0(this, (int)0xfffffeb4, "Torso", "Data", getter, setter, 1);
    }
    ~PropTorsoDesc() {}
};

PropTorsoDesc propTorso;

} // namespace RBX

// 00793d50 ?getHumanoid@HumanoidState@HUMAN@RBX@@QBEPAVHumanoid@3@XZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "humanoid/HumanoidState.h"

RBX::Humanoid * RBX::HUMAN::HumanoidState::getHumanoid() const
{
    return humanoid;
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
