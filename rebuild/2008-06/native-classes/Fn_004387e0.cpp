// native-flags: /O2 /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 004387e0 CList<UINT,UINT>::FreeNode (MFC afxtempl.h instantiation used by afxcommandmanager.cpp; hand-written member instantiation)
#include <afxwin.h>
#include <afxtempl.h>
template void CList<UINT, UINT>::FreeNode(CList<UINT, UINT>::CNode*);
