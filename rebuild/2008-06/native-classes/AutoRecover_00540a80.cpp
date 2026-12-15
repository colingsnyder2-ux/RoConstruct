// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: this is a std::set<int> default constructor wrapper. It calls
// _Tree(const less<int>&, const allocator<int>&) with two empty-object
// temporaries. The allocator reference comes from an identical-COMDAT-folded
// stub (named XMin in the symbol table) called on a one-byte local.

extern "C" void* __fastcall fn_0054e310(void* self, int unusedEdx);
#include <set>
#include <new>
// 00541db0: std::_Tree<_Tset_traits<int,less<int>,allocator<int>,0>>::_Tree(const less<int>&,
// const allocator<int>&) (registry mangling; set<int> default-ctor body).
typedef std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> > SetIntTree541db0;

extern "C" void* __fastcall fn_00540a80(void* self, int unusedEdx)
{
    char allocObj;
    char lessObj;
    void* allocRef = fn_0054e310(&allocObj, 0);
    new (self) SetIntTree541db0(*reinterpret_cast<const std::less<int>*>(&lessObj),
                               *reinterpret_cast<const std::allocator<int>*>(allocRef)); // 00541db0
    return self;
}
