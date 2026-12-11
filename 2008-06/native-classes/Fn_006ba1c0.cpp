// native-flags: /O2 /Ob2 /Oy /GF /GS /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 006ba1c0 CComCtlWrapper::_ImageList_GetImageCount as its own unit (hand-written: AFX_ISOLATIONAWARE_FUNC member from afxcomctl32.h, forced by address-of)
// PARKED: exact only via a non-original keep variable / linkage change / header-call swap (not 1:1, owner audit 12-06). Needs the original referrer (address-taking unit) instead.
#include <afxwin.h>

static int (CComCtlWrapper::*keep_Fn_006ba1c0)(HIMAGELIST) = &CComCtlWrapper::_ImageList_GetImageCount;
