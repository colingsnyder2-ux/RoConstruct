// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /D_AFX_NOFORCE_LIBS /D_CONVERSION_DONT_USE_THREAD_LOCALE /I{headers}/../../../tools/libs/mfc-8.0/atlmfc/include
// R2: CArray<int,int>::SetAtGrow 0070e320 (MFC afxtempl.h template, explicit instantiation).
#include <afxwin.h>
#include <afxtempl.h>
template class CArray<int,int>;
