// INFERRED: object layout is a boost::shared_ptr<slot_base::data_t> at +0/+4
// followed by a sub-object constructed at +8; the class name is unknown.
struct fn_004ea7c0_Obj {
    void* px;
    void* pn;
};

extern "C" int __fastcall fn_004e9ee0(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int fn_006a0920(int a1);
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);
// slot_base::data_t::data_t()
extern "C" void* __fastcall fn_0041ad40(void* self, int unusedEdx);
// shared_ptr<data_t>::reset(data_t*)
extern "C" void __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);

extern "C" fn_004ea7c0_Obj* __fastcall fn_004ea7c0(fn_004ea7c0_Obj* self, int unusedEdx, int* arg1)
{
    self->px = 0;
    self->pn = 0;
    fn_004e9ee0((char*)self + 8, 0, arg1[0], arg1[1], 0);

    void* mem = (void*)fn_006a0920(0x28);
    void* data = 0;
    if (mem)
        data = fn_0041ad40(mem, 0);
    fn_0041b0f0(self, 0, data);
    fn_00595840(self, 0);
    return self;
}

extern "C" int __fastcall fn_004ea2c0(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int fn_006a0920(int a1);
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);
// INFERRED: data_t ctor (0x41ad40) and shared_ptr<data_t>::reset (0x41b0f0) named by their mangled symbols
extern "C" void* __fastcall fn_0041ad40(void* self, int unusedEdx);
extern "C" void __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);

struct Pair2 { int a; int b; };

// INFERRED: layout: shared_ptr<data_t> at +0 (px, pn), function object at +8
struct SlotObj { void* px; int pn; };

extern "C" SlotObj* __fastcall fn_004ea900(SlotObj* self, int unusedEdx, Pair2* arg)
{
    self->px = 0;
    self->pn = 0;
    fn_004ea2c0((char*)self + 8, 0, arg->a, arg->b, 0);
    void* mem = (void*)fn_006a0920(0x28);
    void* d = mem ? fn_0041ad40(mem, 0) : 0;
    fn_0041b0f0(self, 0, d);
    fn_00595840(self, 0);
    return self;
}

struct SlotBase {
    void* px;       // shared_ptr<data_t>::px
    void* pn;       // shared_ptr<data_t>::pn
    char  member[1];  // INFERRED: sub-object at +8 built by fn_004ea320, real type/size unknown
};

extern "C" int __fastcall fn_004ea320(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int fn_006a0920(int a1);
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);
// boost::signals::detail::slot_base::data_t::data_t()
extern "C" void* __fastcall fn_0041ad40(void* self, int unusedEdx);
// boost::shared_ptr<data_t>::reset(data_t*)
extern "C" void __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);

// INFERRED: __thiscall ctor taking a pointer to a 2-dword argument; returns this
extern "C" SlotBase* __fastcall fn_004ea9a0(SlotBase* self, int unusedEdx, const int* arg)
{
    self->px = 0;
    self->pn = 0;
    // INFERRED: EH unwind of the +8 member omitted (type unknown)
    fn_004ea320(self->member, 0, arg[0], arg[1], 0);

    void* mem = (void*)fn_006a0920(0x28);
    void* data = mem ? fn_0041ad40(mem, 0) : 0;
    fn_0041b0f0(self, 0, data);
    fn_00595840(self, 0);
    return self;
}

#include <stdlib.h>

// INFERRED: SignalDesc<RunService, void(float)> modeled as a struct with a thiscall constructor-like member
struct SignalDescObj {
    void init(const char* name, const char* arg);
};

// INFERRED: global SignalDesc object
extern SignalDescObj g_00976164;

// INFERRED: atexit destructor stub for the global descriptor
extern "C" void __cdecl fn_007fdfa0();

extern "C" void fn_007f4b70()
{
    // INFERRED: string literals "Touched" and "part"
    g_00976164.init("Touched", "part");
    atexit(fn_007fdfa0);
}

#include <new>

namespace RBX {
class TextureId {};

namespace Reflection {
// INFERRED: minimal layout; real header unavailable.
class PropDescriptorBase {
public:
    virtual ~PropDescriptorBase() {}
    char pad[0x18 - sizeof(void*)];
};

// INFERRED: member at offset 0x18 owns a heap pointer, freed in its destructor without nulling.
struct OwnedPtr {
    void* p;
    OwnedPtr() : p(0) {}
    ~OwnedPtr() {
        if (p)
            operator delete(p);
    }
};

template<class T, int N>
class BoundProp : public PropDescriptorBase {
public:
    OwnedPtr owned;
};
}

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
