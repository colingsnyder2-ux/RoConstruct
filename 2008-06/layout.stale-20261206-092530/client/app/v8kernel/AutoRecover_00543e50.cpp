// INFERRED: this is std::_Tree<...>::equal_range(const key_type&), the MSVC 2008 form,
// returning pair<iterator, iterator> through a hidden return pointer (arg 1).
// The names of the callees are guesses from how they are used.

// _Root(): ecx = tree, returns pointer to the node pointer (head->_Parent)
extern "C" int* __fastcall fn_005423f0(void* self, int unusedEdx);
// _Isnil(node), _Key(node), _Right(node), _Left(node): plain cdecl, one argument
extern "C" char* __cdecl fn_00541d90(int node);
extern "C" int   __cdecl fn_0054c610(int node);
extern "C" int*  __cdecl fn_00541da0(int node);
extern "C" int*  __cdecl fn_0054c630(int node);
// comparator at this+8: bool compare(a, b), thiscall with two stack args
extern "C" unsigned char __fastcall fn_005424e0(void* self, int unusedEdx, int a, int b);
// iterator(node, container)
extern "C" void __fastcall fn_0054e320(void* self, int unusedEdx, int node, int container);
// pair(const iterator&, const iterator&)
extern "C" void __fastcall fn_005459d0(void* self, int unusedEdx, void* first, void* second);

extern "C" void* __fastcall fn_00543e50(void* self, int unusedEdx, void* retPair, int keyval)
{
    char* tree = (char*)self;
    int pnode = *fn_005423f0(self, 0);
    int lbound = *(int*)(tree + 0x18);
    int ubound = *(int*)(tree + 0x18);

    while (*fn_00541d90(pnode) == 0)
    {
        if (fn_005424e0(tree + 8, 0, fn_0054c610(pnode), keyval))
        {
            pnode = *fn_00541da0(pnode);
        }
        else
        {
            if (*fn_00541d90(ubound) != 0)
            {
                if (fn_005424e0(tree + 8, 0, keyval, fn_0054c610(pnode)))
                    ubound = pnode;
            }
            lbound = pnode;
            pnode = *fn_0054c630(pnode);
        }
    }

    if (*fn_00541d90(ubound) != 0)
        pnode = *fn_005423f0(self, 0);
    else
        pnode = *fn_0054c630(ubound);

    while (*fn_00541d90(pnode) == 0)
    {
        if (fn_005424e0(tree + 8, 0, keyval, fn_0054c610(pnode)))
        {
            ubound = pnode;
            pnode = *fn_0054c630(pnode);
        }
        else
        {
            pnode = *fn_00541da0(pnode);
        }
    }

    int itLower[2];
    int itUpper[2];
    fn_0054e320(itLower, 0, lbound, (int)self);
    fn_0054e320(itUpper, 0, ubound, (int)self);
    fn_005459d0(retPair, 0, itLower, itUpper);
    return retPair;
}

// INFERRED: this looks like std::allocator<ConvexClipper<float>::Face>::destroy(Face*),
// a thiscall member that forwards its one argument to std::_Destroy.
// The allocator class is unknown, so `self` is typed as void*.

namespace Wml {
    template <class Real>
    class ConvexClipper {
    public:
        class Face;
    };
}

namespace std {
    // Implemented elsewhere (0x005460c0).
    template <class T>
    void _Destroy(T* p);
}

typedef Wml::ConvexClipper<float>::Face ClipperFace;

extern "C" void __fastcall fn_005442d0(void* self, int unusedEdx, ClipperFace* p)
{
    std::_Destroy(p);
}

extern "C" int __fastcall fn_005425f0(void* self, int unusedEdx, int a1);

// INFERRED: object layout unknown; first dword is zeroed
struct Obj {
    int first;
};

extern "C" Obj* __fastcall fn_00544320(Obj* self, int unusedEdx, int* arg)
{
    self->first = 0;
    fn_005425f0(self, 0, *arg);
    return self;
}

// INFERRED: constructor-like wrapper; ecx passed through to fn_00545770, which takes 2 stack args per inferred convention but the disassembly pushes none, so declared with no extra args here.
extern "C" int __fastcall fn_00545770(void* self, int unusedEdx);

extern "C" void* __fastcall fn_005443a0(void* self, int unusedEdx)
{
    fn_00545770(self, 0);
    return self;
}

// INFERRED: this looks like a checked std::map/set (_Tree) iterator operator++.
// fn_00542e00 is _Isnil, fn_00541da0 is _Right, fn_0054c640 is _Parent, and
// fn_005450f0 is _Min. The iterator keeps the node pointer at offset 4.
extern "C" void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: the disassembly pushes no stack arg for this call, so the declared arg is dropped.
extern "C" int __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" char* fn_00542e00(int node);
extern "C" int* fn_00541da0(int node);
extern "C" int fn_005450f0(int node);
// INFERRED: the call site pushes one arg and the caller pops it, so this is cdecl rather than thiscall.
extern "C" int* fn_0054c640(int node);

struct TreeIter {
    int container;  // INFERRED: unused here
    int ptr;
};

extern "C" void __fastcall fn_005443c0(TreeIter* self, int unusedEdx)
{
    if (!(unsigned char)fn_00402410(self, 0))
        _invalid_parameter_noinfo();

    if (*fn_00542e00(self->ptr) != 0) {
        // incrementing end(): invalid
        _invalid_parameter_noinfo();
        return;
    }

    int right = *fn_00541da0(self->ptr);
    if (*fn_00542e00(right) == 0) {
        self->ptr = fn_005450f0(*fn_00541da0(self->ptr));
        return;
    }

    int pnode = *fn_0054c640(self->ptr);
    while (*fn_00542e00(pnode) == 0 && self->ptr == *fn_00541da0(pnode)) {
        self->ptr = pnode;
        pnode = *fn_0054c640(self->ptr);
    }
    self->ptr = pnode;
}

// INFERRED: all types are opaque; layout of locals guessed from the frame offsets.
extern "C" {
void __fastcall fn_005410b0(void* self, int unusedEdx);
void __fastcall fn_0053f200(void* self, int unusedEdx, int key);
int __fastcall fn_005409e0(void* self, int unusedEdx, void* out, void* key);
int __fastcall fn_005409b0(void* self, int unusedEdx, void* a1);
int __fastcall fn_00540ed0(void* self, int unusedEdx, int a1);
int fn_006a0920(int a1);
int __fastcall fn_00540390(void* self, int unusedEdx);
void __fastcall fn_00540e60(void* self, int unusedEdx, int src);
int __fastcall fn_00540830(void* self, int unusedEdx, void* key, void* val);
int __fastcall fn_00540e40(void* self, int unusedEdx, int a1);
int __fastcall fn_00540370(void* self, int unusedEdx);
int __fastcall fn_00540e80(void* self, int unusedEdx);
int __fastcall fn_00540e90(void* self, int unusedEdx);
void __fastcall fn_00540e20(void* self, int unusedEdx);
int __fastcall fn_0053f720(void* self, int unusedEdx, int a1);

int __fastcall fn_0053f340(char* self, int unusedEdx, int arg)
{
    int set10[3];
    int it18[3];
    int end2c[3];
    int key24[5];

    fn_005410b0(set10, 0);
    fn_0053f200(key24, 0, arg);
    fn_005409e0(self + 8, 0, it18, key24);
    int endIt = fn_005409b0(self + 8, 0, end2c);
    if ((unsigned char)fn_00540ed0(it18, 0, endIt)) {
        int mem = fn_006a0920(0x24);
        int made = mem ? fn_00540390((void*)mem, 0) : 0;
        fn_00540e60(set10, 0, made);
        int slot = fn_00540830(self + 8, 0, key24, set10);
        fn_00540e40((void*)slot, 0, 0);
    } else {
        int p = fn_00540e90(it18, 0);
        fn_00540e40(set10, 0, p + 0xc);
    }
    fn_00540370(key24, 0);
    int q = fn_00540e80(set10, 0);
    int r = fn_0053f720((void*)q, 0, arg);
    fn_00540e20(set10, 0);
    return r;
}
}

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
