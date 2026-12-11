namespace G3D { const double& inf(); }

// INFERRED: 8-byte iterator pair (ConvexHull-like container iterator)
struct Fn5529b0Iter { int a; int b; };

extern "C" Fn5529b0Iter* __fastcall fn_00540660(void* self, int unusedEdx, Fn5529b0Iter* out);
extern "C" Fn5529b0Iter* __fastcall fn_00540630(void* self, int unusedEdx, Fn5529b0Iter* out);
extern "C" void* __fastcall fn_00541180(Fn5529b0Iter* it);
extern "C" void __fastcall fn_00541160(Fn5529b0Iter* it);
extern "C" bool __fastcall fn_00540f20(Fn5529b0Iter* it, int unusedEdx, Fn5529b0Iter* other);
extern "C" float __fastcall fn_00552e00(void* self, int unusedEdx, int a1);

extern "C" void* __fastcall fn_005529b0(char* self, int unusedEdx, int arg)
{
    void* result = 0;
    float best = (float)G3D::inf();
    Fn5529b0Iter tmp;
    Fn5529b0Iter end = *fn_00540660(self + 8, 0, &tmp);
    Fn5529b0Iter it;
    fn_00540630(self + 8, 0, &it);
    for (;; fn_00541160(&it)) {
        if (!fn_00540f20(&it, 0, &end))
            break;
        float d = fn_00552e00(fn_00541180(&it), 0, arg);
        if (best > d) {
            result = fn_00541180(&it);
            best = d;
        }
    }
    return result;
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
