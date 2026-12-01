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

// INFERRED: The supplied symbols for 0x00541030, 0x0071f210,
// 0x004e6c00, and 0x00502a70 appear to be folded functions.
// Their displayed signatures do not establish the actual object types
// and ABIs used here. A linkable, byte-exact definition is unresolved.
//
// Observed control flow:
// enabled: erase from self+0x48; if erased, insert into self+0x28;
//          call fn_0053f340(self, node).
// disabled: erase from self+0x28; if erased, insert into self+0x48;
//           obtain a handle from node; if valid, call fn_005400f0;
//           call fn_0053f470(self, node); release the handle.
