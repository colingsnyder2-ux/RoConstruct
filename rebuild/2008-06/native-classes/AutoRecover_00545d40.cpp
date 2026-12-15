// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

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

// INFERRED: _Checked_base(it) returns the iterator's base pointer (it->ptr);
// cf. 1-arg use in AutoRecover_00553380.cpp.
extern "C" inline int fn_005534c0(VecIter* it, int extra) { return it->ptr; }
#include <vector>
// 005468c0: stdext::_Checked_assign_from_base for _Vector_iterator<ConvexHull2<float>::SortedVertex>
// (registry mangled name).
namespace Wml {
template <class Real> class ConvexHull2 {
public:
    class SortedVertex {
    public:
        Real x, y;
        int index;
    };
};
}
#include <xtree>
// 004d71d0: std::_Iterator_base_aux::_Same_container (registry ?_Same_container@_Iterator_base_aux@std@@QBE_NABV12@@Z).

// INFERRED: find-if loop over 4-byte elements; returns first element for which the
// callee returns true, or `last` (body AutoRecover_00546880.cpp, server-matched).
extern "C" int* fn_00546880(int* first, int* last, int val)
{
    while (first != last)
    {
        if (reinterpret_cast<const std::_Iterator_base_aux*>(first)->_Same_container(*reinterpret_cast<const std::_Iterator_base_aux*>((const void*)val)))
            break;
        ++first;
    }
    return first;
}

extern "C" VecIter fn_00545d40(VecIter first, VecIter last, int val)
{
    int base = fn_005534c0(&last, val);
    int base2 = fn_005534c0(&first, base);
    int res = (int)fn_00546880((int*)base2, (int*)base, val);
    Wml::ConvexHull2<float>::SortedVertex* resPtr = (Wml::ConvexHull2<float>::SortedVertex*)res;
    std::_Checked_assign_from_base(reinterpret_cast<std::_Vector_iterator<Wml::ConvexHull2<float>::SortedVertex, std::allocator<Wml::ConvexHull2<float>::SortedVertex> >&>(first), resPtr); // 005468c0

    VecIter out;
    out.proxy = first.proxy;
    out.ptr = first.ptr;
    return out;
}
