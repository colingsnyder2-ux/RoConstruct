// roc 2008-06 00438030  CList<DWORD,DWORD>::RemoveAll (48 bytes), MFC afxtempl.h template instantiation.
// Was mined as the whole Feature Pack unit afxcolorbar.cpp (roc-lib mfc-9.0 SP1), which drags in ~170 undefined
// CMFC*/CPane symbols the RTM exe never had. The function is just the afxtempl.h template, so instantiate it from
// the RTM headers (tools/libs/mfc-9.0-rtm).
// original analog function: ?RemoveAll@?$CList@KK@@QAEXXZ
#include <afxwin.h>
#include <afxtempl.h>
template void CList<DWORD, DWORD>::RemoveAll();
