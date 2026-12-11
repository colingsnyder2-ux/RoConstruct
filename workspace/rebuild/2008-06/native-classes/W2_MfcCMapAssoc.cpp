// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_AFXDLL /D_MBCS
// Recovered: W2: 00708080 CMap<int,int,UINT,UINT>::GetAssocAt (explicit instantiation; the exe calls CompareElements out of line 0071c2e0,
// reproduced with auto_inline(off) over afxtempl.h).
#include <afxwin.h>
#pragma auto_inline(off)
#include <afxtempl.h>
template class CMap<int, int, UINT, UINT>;
