// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 00721410 = CMap<UINT,UINT,UINT,UINT>::Lookup(UINT, UINT&) const (MFC afxtempl.h instance; GetAssocAt 00708080).
#include <afxwin.h>
#include <afxtempl.h>
template class CMap<UINT, UINT, UINT, UINT>;
