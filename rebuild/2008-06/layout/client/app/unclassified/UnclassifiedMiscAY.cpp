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
