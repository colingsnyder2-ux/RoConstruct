#include <new>

// INFERRED: object layout unknown; allocator lives at self+0xc (ecx+0xc passed to allocate).
extern "C" int __fastcall fn_00550e10(void* alloc, int unusedEdx, int count);
extern "C" int __fastcall fn_00545a10(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);

// INFERRED: target is unnamed; the disassembly shows 5 stack args read from [ebp+8..0x18] (last one a byte).
extern "C" void* __fastcall fn_005441a0(char* self, int unusedEdx, int a1, int a2, int a3, int a4, unsigned char a5)
{
    void* where = (void*)fn_00550e10(self + 0xc, 0, 1);
    void* mem = ::operator new(0x18, where);
    void* node = 0;
    if (mem)
        node = (void*)fn_00545a10(mem, 0, a1, a2, a3, a4, a5);
    return node;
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
