// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: object holds a std::set<int> at offset 8; the target is its (non-inlined) destructor wrapper.
#include <set>
// 00540dc0: std::_Tree<_Tset_traits<int,...>> destructor (registry ??1?$_Tree@V?$_Tset_traits@HU?$less@H@std@@V?$allocator@H@2@$0A@@std@@@std@@QAE@XZ).
extern "C" void __fastcall fn_005404d0(char* self, int unusedEdx)
{
    reinterpret_cast<std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> >*>(self + 8)->std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> >::~_Tree(); // 00540dc0
}
