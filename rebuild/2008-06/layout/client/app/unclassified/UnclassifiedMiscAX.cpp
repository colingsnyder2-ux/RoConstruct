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

// INFERRED: std::allocator<T>::max_size() for 4-byte T (0x1fffffff = UINT_MAX/8 style bound), max(1, n) form.
struct Allocator550de0 {};

extern "C" unsigned int __fastcall fn_00550de0(Allocator550de0* self, int unusedEdx)
{
    unsigned int count = 0x1fffffff;
    return count > 0 ? count : 1;
}

// INFERRED: the symbol names in the disassembly comments do not match what the
// callees do (address collisions), so every callee is declared by address.
// The class layout is guessed from raw offsets.

extern "C" {
void* __fastcall fn_0071f210(void* self, int unusedEdx);
void* __fastcall fn_004e8160(void* self, int unusedEdx, float a1);
void* __fastcall fn_004f0810(void* self, int unusedEdx);
void* __fastcall fn_004782d0(void* self, int unusedEdx);
void* __fastcall fn_00514390(void* self, int unusedEdx);
void* __fastcall fn_00489470(void* self, int unusedEdx);
void* __fastcall fn_00481520(void* self, int unusedEdx);
int __fastcall fn_005527f0(void* self, int unusedEdx);
int __fastcall fn_00540560(void* self, int unusedEdx);
void* __fastcall fn_004d7560(void* self, int unusedEdx, void* other);
void __fastcall fn_00502a70(void* self, int unusedEdx);
void* fn_00551730();
int __fastcall fn_004dc4e0(void* self, int unusedEdx, int a1);

// INFERRED: unknown globals, named by address
extern unsigned char g_009738a0;
extern int g_00972894;
extern int g_0097288c;
// INFERRED: vtable of the derived class (unknown), named by address
extern void* g_0082d258[];
}

typedef int (__fastcall *VFn0)(void* self, int unusedEdx);
typedef void* (__fastcall *VFn1)(void* self, int unusedEdx, void* out);

static inline void** vtbl(void* o)
{
    return *(void***)o;
}

extern "C" void* __fastcall fn_00551f30(void* self, int unusedEdx, void* arg1)
{
    char* p = (char*)self;

    void* src = fn_0071f210(arg1, 0);
    fn_004e8160(self, 0, *(float*)((char*)src + 0x18));

    // INFERRED: derived-class vtable
    *(void***)self = g_0082d258;

    fn_004f0810(p + 0x28, 0);
    fn_004f0810(p + 0x2c, 0);
    fn_004782d0(p + 0x30, 0);

    void* o = fn_0071f210(arg1, 0);
    p[0x60] = (char)((VFn0)vtbl(o)[3])(o, 0);

    o = fn_0071f210(arg1, 0);
    p[0x61] = (char)((VFn0)vtbl(o)[4])(o, 0);

    fn_00514390(p + 0x68, 0);
    fn_00489470(p + 0xb8, 0);
    fn_00481520(p + 0xd8, 0);
    fn_005527f0(p + 0xe4, 0);
    fn_00540560(p + 0xf0, 0);

    if (g_009738a0 == 0) {
        void* o2 = fn_0071f210(arg1, 0);
        void* tmp = 0;
        void* r = ((VFn1)vtbl(o2)[5])(o2, 0, &tmp);
        void* held = r;
        fn_004d7560(p + 0x28, 0, held);
        fn_00502a70(&tmp, 0);
    }

    g_00972894 = g_00972894 + 1;
    g_0097288c = g_0097288c - 1;

    if (g_009738a0 != 0) {
        void* mat = fn_00551730();
        fn_004dc4e0(p + 0x28, 0, (int)mat);
        void* o3 = fn_0071f210(p + 0x28, 0);
        ((VFn0)vtbl(o3)[3])(o3, 0);
    }

    return self;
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

// INFERRED: layout from offsets only; vector at +0xc, count at +0x24.
struct Node {
    char pad[0xc];
    char vec[0x18];
    int count;
};

extern "C" int __fastcall fn_00546320(void* self, int unusedEdx);
extern "C" void __fastcall fn_00546210(void* self, int unusedEdx, int* v);
extern "C" int* __fastcall fn_00552e60(void* self, int unusedEdx, int a1);
extern "C" Node* __fastcall fn_005529b0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_005528e0(void* self, int unusedEdx, int a1, Node* a2);

extern "C" int __fastcall fn_005528e0(void* self, int unusedEdx, int a1, Node* a2)
{
    while (1) {
        if (fn_00546320(a2->vec, 0) == a2->count) {
            fn_00546210(a2->vec, 0, &a1);
            a2->count++;
            return 1;
        }
        int v = *fn_00552e60(a2->vec, 0, a2->count);
        Node* r = fn_005529b0(self, 0, v);
        if (r == a2) {
            a2->count++;
            continue;
        }
        *fn_00552e60(a2->vec, 0, a2->count) = a1;
        return fn_005528e0(self, 0, v, r) + 1;
    }
}
