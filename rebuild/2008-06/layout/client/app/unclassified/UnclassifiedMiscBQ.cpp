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

// INFERRED: this looks like std::vector<T>::pop_back with a 4-byte element;
// [this+0x10] is _Mylast and fn_00552fd0 is empty().
struct PodVec4 {
    int pad0;
    int pad1;
    int pad2;
    int pad3;
    char* last; // +0x10
};

// INFERRED: the disassembly pushes no stack args for this call, so the
// 2 stack args in the supplied declaration are dropped. Returns bool in al.
extern "C" unsigned char __fastcall fn_00552fd0(void* self, int unusedEdx);
extern "C" void __fastcall fn_005467b0(void* self, int unusedEdx, void* first, void* last);

extern "C" void __fastcall fn_00552ec0(PodVec4* self, int unusedEdx)
{
    if (!fn_00552fd0(self, 0)) {
        fn_005467b0(self, 0, self->last - 4, self->last);
        self->last = self->last - 4;
    }
}

// INFERRED: std::for_each over vector<EdgePlus> (0x28-byte elements), checked iterators (8 bytes), 8-byte functor returned by value
struct EdgeIter { void* proxy; char* ptr; };
struct EdgeFunc { int a; int b; };

extern "C" char* fn_005534c0(EdgeIter* it);
extern "C" int __fastcall fn_005534e0(void* self, int unusedEdx, int a1);

extern "C" EdgeFunc fn_00553380(EdgeIter first, EdgeIter last, EdgeFunc func)
{
    char* p = fn_005534c0(&first);
    char* e = fn_005534c0(&last);
    for (; p != e; p += 0x28)
        fn_005534e0(&func, 0, (int)p);
    return func;
}

// INFERRED: object is an opaque struct whose first dword member is set from arg1
struct fn_00553480_Obj {
    int first;
};

extern "C" fn_00553480_Obj* __fastcall fn_00553480(fn_00553480_Obj* self, int unusedEdx, int arg1, int arg2)
{
    self->first = arg1;
    return self;
}

// INFERRED: the target is an unnamed SceneManager-like clear/destroy routine, so it is declared as a plain fn_ function.
// INFERRED: the disassembly pushes no argument to fn_00540d60, so it is declared with 0 stack args.
//           This deviates from the supplied "1 stack arg" declaration, which would push an extra dword.
// INFERRED: iterator type is an opaque 8-byte struct (the locals sit at ebp-8 and ebp-0x10).

struct FnIter {
    void* a;
    int   b;
};

struct SceneClearSelf;

extern "C" int   __fastcall fn_00540d60(void* self, int unusedEdx);
extern "C" void* __fastcall fn_0054f140(void* self, int unusedEdx, FnIter* out);               // set<int>::begin
extern "C" int   __fastcall fn_005409b0(void* self, int unusedEdx, FnIter* out);               // end
extern "C" unsigned char __fastcall fn_00540f20(FnIter* self, int unusedEdx, FnIter* other);   // operator!=
extern "C" char* __fastcall fn_00540e90(FnIter* self, int unusedEdx);                          // operator*
extern "C" void* __fastcall fn_00540e80(void* self, int unusedEdx);                            // GetQuantity-like accessor
extern "C" int   __fastcall fn_005404b0(void* self, int unusedEdx);
extern "C" void* __fastcall fn_00540eb0(FnIter* self, int unusedEdx);                          // operator++
extern "C" void  __fastcall fn_004d8310(void* self, int unusedEdx);                            // SceneManager::clearScene

extern "C" void __fastcall fn_0053f6a0(SceneClearSelf* self, int unusedEdx)
{
    char* p = (char*)self;
    fn_00540d60(p + 0x28, 0);
    fn_00540d60(p + 0x48, 0);

    FnIter it;
    FnIter end;
    fn_0054f140(p + 8, 0, &it);
    fn_005409b0(p + 8, 0, &end);

    while (fn_00540f20(&it, 0, &end)) {
        char* v = fn_00540e90(&it, 0);
        void* q = fn_00540e80(v + 0xc, 0);
        fn_005404b0(q, 0);
        fn_00540eb0(&it, 0);
    }

    fn_004d8310(self, 0);
}
