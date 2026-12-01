// INFERRED: this is std::_Tree::_Lrotate (red-black tree left rotation) from the MSVC 2008 STL.
// INFERRED: fn_0054c630 is _Right, fn_00541da0 is _Left, fn_0054c640 is _Parent,
// INFERRED: fn_00541d90 is _Isnil, and fn_005423f0 is _Root.
// INFERRED: the disassembly pushes one stack argument for fn_0054c630 and fn_00541da0, so they
// are declared with one argument each, as static cdecl accessors. This differs from the
// 3-argument and thiscall declarations suggested in the task.

extern "C" int* fn_0054c630(int node);
extern "C" int* fn_00541da0(int node);
extern "C" char* fn_00541d90(int node);
extern "C" int* fn_0054c640(int node);
extern "C" int* __fastcall fn_005423f0(void* self, int unusedEdx);

extern "C" void __fastcall fn_00544070(void* self, int unusedEdx, int wherenode)
{
    int pnode = *fn_0054c630(wherenode);

    *fn_0054c630(wherenode) = *fn_00541da0(pnode);

    if (*fn_00541d90(*fn_00541da0(pnode)) == 0)
        *fn_0054c640(*fn_00541da0(pnode)) = wherenode;

    *fn_0054c640(pnode) = *fn_0054c640(wherenode);

    if (wherenode == *fn_005423f0(self, 0))
        *fn_005423f0(self, 0) = pnode;
    else if (wherenode == *fn_00541da0(*fn_0054c640(wherenode)))
        *fn_00541da0(*fn_0054c640(wherenode)) = pnode;
    else
        *fn_0054c630(*fn_0054c640(wherenode)) = pnode;

    *fn_00541da0(pnode) = wherenode;
    *fn_0054c640(wherenode) = pnode;
}

// INFERRED: 8-byte value returned via out pointer (arg1); arg2 unused. Callee is SortedVertex ctor (reset of *this).
extern "C" void __fastcall fn_005428f0(void* self, int unusedEdx);

extern "C" int* __fastcall fn_00544570(int* self, int unusedEdx, int* out, int unused)
{
    int a = self[0];
    int b = self[1];
    fn_005428f0(self, 0);
    out[0] = a;
    out[1] = b;
    return out;
}

// INFERRED: no class header was provided, so a minimal local declaration of
// Wml::ConvexHull2<float>::SortedVertex stands in for it. The real layout is
// unknown. The callee at 0x5446d0 carries the same mangled name as the target
// in the disassembly comment; it is probably a member sub-object constructor
// (for example Vector2<float>), so it is declared as a plain extern "C" helper.

extern "C" void __fastcall fn_005446d0(void* self, int unusedEdx);

namespace Wml {

template <class Real>
class ConvexHull2;

template <>
class ConvexHull2<float>
{
public:
    class SortedVertex
    {
    public:
        SortedVertex();

        // INFERRED: member layout
        float m_fPoint[2];
        int   m_iIndex;
    };
};

ConvexHull2<float>::SortedVertex::SortedVertex()
{
    fn_005446d0(this, 0);
}

} // namespace Wml

// INFERRED: both callees pop one stack arg at the call site (add esp,4), so they are declared with one cdecl arg.
extern "C" int* fn_0054c630(int a1);
extern "C" char* fn_00542e00(int a1);

// INFERRED: node is a pointer-sized handle. fn_0054c630 returns a pointer to its next link.
extern "C" int fn_005450f0(int node)
{
    while (*fn_00542e00(*fn_0054c630(node)) == 0)
        node = *fn_0054c630(node);
    return node;
}

#include <set>

// INFERRED: the owning class is unknown. The disassembly only shows a std::set<int>
// at offset 0xc, whose _Tree destructor is called; the 12 bytes before it are padding.
struct Holder547020 {
    int pad[3];
    std::set<int> items;
};

extern "C" void __fastcall fn_00547020(Holder547020* self, int unusedEdx)
{
    typedef std::set<int> IntSet;
    self->items.~IntSet();
}

extern "C" int __fastcall fn_005444a0(void* self, int unusedEdx, int a1, int a2);

// INFERRED: __thiscall, ecx = this; passes (this->field10, this) to helper with ecx = arg1, returns arg1.
extern "C" int __fastcall fn_0054c1d0(void* self, int unusedEdx, int arg1)
{
    int field10 = *(int*)((char*)self + 0x10);
    fn_005444a0((void*)arg1, 0, field10, (int)self);
    return arg1;
}

#include <string>
#include <stdexcept>

// INFERRED: derived class of std::logic_error (vtable 0x80b11c); ctor takes a string ref.
struct DerivedLogicError : public std::logic_error {
    DerivedLogicError(const std::string& msg);
};

DerivedLogicError::DerivedLogicError(const std::string& msg) : std::logic_error(msg) {}

extern "C" DerivedLogicError* __fastcall fn_00402480(DerivedLogicError* self, int unusedEdx, const std::string& msg) {
    return new (self) DerivedLogicError(msg);
}
