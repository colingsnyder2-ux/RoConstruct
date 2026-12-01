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

// INFERRED: std::vector<Vertex>::operator[] with checked-iterator debug-less assert (_invalid_parameter_noinfo); element size 0x28, begin pointer at +0xc.
struct ClipVertex { char data[0x28]; };

struct ClipVertexVector {
    int pad0;
    int pad1;
    int pad2;
    ClipVertex* first;
    ClipVertex* last;
    ClipVertex* end;
    unsigned size() const;
    ClipVertex& operator[](unsigned i) const;
};

extern "C" unsigned __fastcall fn_00546400(ClipVertexVector* self, int unusedEdx);
extern "C" void __stdcall _invalid_parameter_noinfo_stub(void);
extern "C" void (__cdecl *__imp__invalid_parameter_noinfo)(void);

extern "C" ClipVertex* __fastcall fn_00546290(ClipVertexVector* self, int unusedEdx, unsigned index)
{
    if (!(index < fn_00546400(self, 0)))
        __imp__invalid_parameter_noinfo();
    while (0) {}
    return &self->first[index];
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
