// native-flags: /Od /Ob0 /GS /EHsc /MD /D_AFXDLL /D_MBCS
// 2008-06 00550c00: std::allocator<std::set<int>::_Node>::allocate (VS2008 xmemory), /Od STL instance (ICF'd with 00545b50, 00550e10).
#define _DLL
#include <set>
template class std::set<int>;
