extern "C" int __fastcall fn_00545bd0(void* self, int unusedEdx, int a1);

// INFERRED: layout from the disassembly: three dwords, a sub-object at +0xc, two bytes at +0x14/+0x15.
struct Fn00545a10Obj {
    int f0;
    int f4;
    int f8;
    int sub;
    unsigned char b14;
    unsigned char b15;
};

extern "C" Fn00545a10Obj* __fastcall fn_00545a10(Fn00545a10Obj* self, int unusedEdx, int a1, int a2, int a3, int a4, unsigned char a5)
{
    self->f0 = a1;
    self->f4 = a2;
    self->f8 = a3;
    fn_00545bd0(&self->sub, 0, a4);
    self->b14 = a5;
    self->b15 = 0;
    return self;
}

// INFERRED: the target is a free cdecl function that takes two checked vector
// iterators and a third value by value, and returns an iterator by value
// (hidden return pointer at [ebp+8]). It looks like an STL algorithm wrapper
// of the form "first = _Checked_assign_from_base(first, f(_Checked_base(first),
// _Checked_base(last), val))".
// The mangled callee names are truncated in the disassembly, so they use the
// fn_<address> convention.
// The disassembly's "add esp, 4" after each _Checked_base call suggests a
// calling convention this declaration does not reproduce exactly.

struct VecIter {
    int proxy;
    int ptr;
};

extern "C" int fn_005534c0(VecIter* it, int extra);
extern "C" int fn_005468c0(VecIter* dst, int* src);
extern "C" int fn_00546880(int a1);

extern "C" VecIter fn_00545d40(VecIter first, VecIter last, int val)
{
    int base = fn_005534c0(&last, val);
    int base2 = fn_005534c0(&first, base);
    int res = fn_00546880(base2);
    fn_005468c0(&first, &res);

    VecIter out;
    out.proxy = first.proxy;
    out.ptr = first.ptr;
    return out;
}

// INFERRED: args are two 8-byte by-value iterator structs (ebp+8, ebp+0x10); real types unknown.
struct Iter { int a; int b; };

struct Self545da0 {
    unsigned int count;   // [0]
    unsigned int modulo;  // [4]
};

extern "C" void __fastcall fn_00540f50(Iter* self, int unusedEdx);
extern "C" bool __fastcall fn_00540f20(Iter* self, int unusedEdx, Iter* other);
extern "C" void* __fastcall fn_005462c0(Iter* self, int unusedEdx);
extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" int __fastcall fn_00546290(void* self, int unusedEdx, int a1);
extern "C" void __fastcall fn_00546210(void* self, int unusedEdx, int* a1);

extern "C" void __fastcall fn_00545da0(Self545da0* self, int unusedEdx, Iter cur, Iter end)
{
    unsigned int i = 0;
    for (;; fn_00540f50(&cur, 0)) {
        if (!fn_00540f20(&cur, 0, &end))
            break;
        int q = fn_00540e80(fn_005462c0(&cur, 0), 0);
        int* p = &q;
        char* e = (char*)fn_00546290((char*)self + 8, 0, (int)i);
        fn_00546210(e + 0xc, 0, p);
        i = (i + 1) % self->modulo;
        self->count++;
    }
}

// INFERRED: callee names are mislabeled analogs; real types unknown. Treat as
// "ctor(self, other): self->field0 = 0; self->setPointer(other->count())".
struct Obj545e30 {
    int field0;
};

extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" void __fastcall fn_00598fa0(Obj545e30* self, int unusedEdx, int value);

extern "C" Obj545e30* __fastcall fn_00545e30(Obj545e30* self, int unusedEdx, void* arg1)
{
    self->field0 = 0;
    fn_00598fa0(self, 0, fn_00540e80(arg1, 0));
    return self;
}

// INFERRED: layout and helper signatures taken from the disassembly only; not compiled or diffed.
extern "C" int __fastcall fn_00540fb0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00540ce0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" int __fastcall fn_005410d0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_005400f0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_0053f470(void* self, int unusedEdx, int a1);
extern "C" void __fastcall fn_00541030(void* self);
extern "C" int __fastcall fn_0071f210(int self, int unusedEdx, void* out);
extern "C" void __fastcall fn_004e6c00(int self);
extern "C" void __fastcall fn_004d8320(void* self, int unusedEdx, int a1);
extern "C" void __fastcall fn_00502a70(void* self);

struct Tmp8 { int a, b; };

extern "C" void __fastcall fn_0053f580(char* self, int unusedEdx, int arg)
{
    {
        Tmp8 t;
        fn_00540fb0(&t, 0, arg);
        fn_00540ce0(self + 0x28, 0, (int)&t);
        fn_00541030(&t);
    }
    {
        Tmp8 t;
        fn_00540fb0(&t, 0, arg);
        fn_00540ce0(self + 0x48, 0, (int)&t);
        fn_00541030(&t);
    }
    int ptr[4];
    int r = fn_0071f210(arg, 0, ptr);
    fn_004e6c00(r + 0x20);
    if ((unsigned char)fn_00402410(ptr, 0)) {
        int tmp;
        int copy = fn_005410d0(&tmp, 0, (int)ptr);
        fn_005400f0(self, 0, copy);
        fn_004d8320(self, 0, arg);
    } else {
        fn_004d8320(self, 0, arg);
    }
    fn_0053f470(self, 0, arg);
    fn_00502a70(ptr);
}

// INFERRED: std::allocator<T>::max_size() for 4-byte T (0x1fffffff = UINT_MAX/8 style bound), max(1, n) form.
struct Allocator550de0 {};

extern "C" unsigned int __fastcall fn_00550de0(Allocator550de0* self, int unusedEdx)
{
    unsigned int count = 0x1fffffff;
    return count > 0 ? count : 1;
}

// INFERRED: the target is the default constructor of G3D::Array<const void*>.
// No header excerpt was available, so a minimal local declaration of the class is
// used. It only exists to produce the mangled name of the private init(int,int)
// callee, ?init@?$Array@PBX@G3D@@AAEXHH@Z. The real member layout is unknown and
// not needed here.
namespace G3D {

template <class T>
class Array {
public:
    Array* construct_() {
        init(0, 0);
        return this;
    }

private:
    void init(int numElements, int maxElements);
};

}

extern "C" G3D::Array<const void*>* __fastcall fn_005527f0(G3D::Array<const void*>* self, int unusedEdx)
{
    return self->construct_();
}

// INFERRED: unknown class layout; first dword zeroed, second holds arg, subobject at +8.
struct Fn005528a0Obj {
    int field0;
    int field4;
    int sub[1];
};

extern "C" int __fastcall fn_00552f10(void* self, int unusedEdx, int a1);

extern "C" Fn005528a0Obj* __fastcall fn_005528a0(Fn005528a0Obj* self, int unusedEdx, int arg1)
{
    self->field0 = 0;
    self->field4 = arg1;
    fn_00552f10(&self->sub, 0, arg1);
    return self;
}
