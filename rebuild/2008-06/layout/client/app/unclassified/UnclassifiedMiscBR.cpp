#include <set>

extern "C" int __fastcall fn_00553620(void* self, int unusedEdx, int a1, int a2, int a3, int a4);

// INFERRED: class unknown; member at +4 is a container, helper takes (bool, this, set copy, 0)
struct Fn005534e0Obj {
    int pad0;
    int member4;
};

extern "C" void __fastcall fn_005534e0(Fn005534e0Obj* self, int unusedEdx, const std::set<int>& arg1)
{
    std::set<int> copy(arg1);
    bool flag = false;
    fn_00553620(&self->member4, 0, (int)flag, (int)self, (int)&copy, 0);
}

// INFERRED: the disassembly reads its argument from [ebp+8] and returns with a plain
// `ret`, so the target is a cdecl function taking one pointer. This contradicts the
// "__thiscall, 0 stack args" hint in the task header, and I followed the code.
// INFERRED: the callee at 0x53f9e0 is called with a single pushed argument (self + 0x24),
// so I declare it with one argument instead of the three in the inferred declaration.
extern "C" unsigned char fn_0053f9e0(void* a1);
extern "C" unsigned char fn_0053f970(void* a1);

extern "C" bool fn_0053f920(char* self)
{
    if (fn_0053f9e0(self + 0x24) && fn_0053f970(self))
        return true;
    return false;
}

// INFERRED: the object is a boost::signals slot-like wrapper: [0]/[4] hold a
// shared_ptr<data_t>, and the 16-byte functor lives at +8.

struct Func16 {
    int a, b, c, d;
};

struct SlotObj {
    void* px;          // shared_ptr<data_t>::px
    void* pn;          // shared_ptr<data_t>::pn
    int   functor[4];  // function object at +8
};

extern "C" int  __fastcall fn_004e9fa0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);
extern "C" int  fn_006a0920(int a1);
extern "C" int  __fastcall fn_00595840(void* self, int unusedEdx);
// data_t::data_t()
extern "C" void* __fastcall fn_0041ad40(void* self, int unusedEdx);
// shared_ptr<data_t>::reset(data_t*)
extern "C" void  __fastcall fn_0041b0f0(void* self, int unusedEdx, void* p);

extern "C" SlotObj* __fastcall fn_004ea490(SlotObj* self, int unusedEdx, const Func16* arg)
{
    self->px = 0;
    self->pn = 0;

    Func16 f = *arg;
    fn_004e9fa0(&self->functor[0], 0, f.a, f.b, f.c, f.d, 0);

    void* mem = (void*)fn_006a0920(0x28);
    void* data = 0;
    if (mem)
        data = fn_0041ad40(mem, 0);
    fn_0041b0f0(self, 0, data);

    fn_00595840(self, 0);
    return self;
}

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
