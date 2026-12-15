// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/boost_1_34_1/src
struct Slot { int a; int b; int c; };
extern "C" void* __stdcall fn_005875e0(void* desc);
struct SpCounted_4e8e70 { virtual void dispose(); virtual void destroy(); long use; long weak; };
struct SharedCount_4e8e70 { SpCounted_4e8e70* pi; };
struct SlotData_4e8e70 { int unk0; int unk4; int unk8; };
struct SlotImpl_4e8e70 { char pad[0x1c]; SlotData_4e8e70* data; };
struct Slot_4e8e70 { SlotImpl_4e8e70* impl; int unk4; char function[1]; };
struct Connection_4e8e70 { int unk0; void* weakPtr; void* weakCnt; bool blocked; };
struct AnyHolder_4e8e70 { virtual void destroyDeleting(int flags); };
#include <new>
// 006a0920: ::operator new(size) (6-byte import thunk jmp [IAT]; ??2@YAPAXI@Z)
#include <boost/shared_ptr.hpp>
// 0042a800: boost::detail::shared_count ctor template<int>(int*) (registry pdb mangling).
namespace RBX { class IRenderable { public: ~IRenderable(); }; }
// 0047d410: RBX::IRenderable::~IRenderable (registry pdb mangling; the sketch's p, p
// arguments are dropped - the real callee is thiscall with no parameters).
#include <boost/any.hpp>
#include <boost/function.hpp>
// 004b1aa0: boost::any ctor from boost::function<void(float,float)> (registry pdb mangling).
#include <boost/signals/slot.hpp>
// 004915b0: boost::signals::detail::slot_base::get_data() const (boost 1.34 slot.hpp:36, public).
extern "C" Connection_4e8e70* __fastcall fn_0056a900(void* self, int unusedEdx, Connection_4e8e70* ret, void* slotData, void* any, void* group);
// INFERRED: signal connect returning Connection (body AutoRecover_004e8e70.cpp, adapted signature).
extern "C" int __fastcall fn_004e8e70(void* selfPtr, int unusedEdx, void* a1, void* a2, void* a3, int a4)
{
    Connection_4e8e70* ret = (Connection_4e8e70*)a1;
    int* value = (int*)a2;
    Slot_4e8e70* slot = (Slot_4e8e70*)a3;
    SlotData_4e8e70* sd = slot->impl->data;
    if (sd == 0 || sd->unk8 == 0) {
        ret->weakPtr = 0;
        ret->weakCnt = 0;
        ret->blocked = false;
        return (int)ret;
    }
    int* p = (int*)::operator new(4);
    if (p)
        *p = *value;
    SharedCount_4e8e70 sc;
    new (&sc) boost::detail::shared_count(p); // 0042a800
    SharedCount_4e8e70 tmp;
    reinterpret_cast<RBX::IRenderable*>(&tmp)->~IRenderable(); // 0047d410
    struct { void* a; void* b; } anyStore;
    new (&anyStore) boost::any(*reinterpret_cast<boost::function<void (float, float)>*>(slot->function)); // 004b1aa0
    struct { void* p; void* c; } dataPtr;
    new (&dataPtr) boost::shared_ptr<boost::signals::detail::slot_base::data_t>(reinterpret_cast<boost::signals::detail::slot_base*>(slot)->get_data()); // 004915b0
    char group[8];
    Connection_4e8e70* r = fn_0056a900(selfPtr, 0, ret, dataPtr.p, &anyStore, group);
    AnyHolder_4e8e70* h = (AnyHolder_4e8e70*)anyStore.a;
    if (h)
        h->destroyDeleting(1);
    SpCounted_4e8e70* pi = sc.pi;
    if (pi) {
        if (_InterlockedDecrement(&pi->use) == 0) {
            pi->dispose();
            if (_InterlockedDecrement(&pi->weak) == 0)
                pi->destroy();
        }
    }
    return (int)r;
}

// INFERRED: 5875e0 takes one stack arg (no ecx set); remaining 4 pushes feed 4e8e70.
extern "C" Slot* __fastcall fn_004e9020(void* self, int unusedEdx, Slot* out, void* desc, void* a3, void* a4)
{
    volatile int zero = 0;
    (void)zero;
    if (desc) {
        void* sig = fn_005875e0(desc);
        fn_004e8e70((char*)sig + 0x10, 0, out, &a4, a3, 0);
        return out;
    }
    out->b = 0;
    out->c = 0;
    *((char*)out + 0xc) = 0;
    return out;
}
