// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mfc-noinline-pcxstr
#include "CSaveToRobloxDialog.h"

// Original unit at 0044f500..0044f6ff: the ctors of the dialogs derived from CSaveToRobloxDialog
// (0044f500 Publish, 0044f5c0 Upload, 0044f660 SaveModel; one shared __ehhandler 007c16d2) and
// ??_GCPublishAsPlaceDialog 0044f5a0, which calls ??1CSaveToRobloxDialog 0045fe20 out of line.
// The base class (0045fe20..0045ff20) is another TU, so its dtor is declared only here and the
// derived scalar-deleting dtors stay out-of-line calls (Publish and SaveModel fold to 0044f5a0).
// CUploadPlaceDialog (0044f5c0, /Game/Upload.aspx) is not used by this build.

// Original 004060d0 returns the application-owned base URL CString.
CString applicationBaseUrl();

CPublishAsPlaceDialog::CPublishAsPlaceDialog(IDispatch* dispatch, CWnd* parent)
    : CSaveToRobloxDialog(dispatch, applicationBaseUrl() + "/IDE/Upload.aspx", parent) {}

CSaveModelToRobloxDialog::CSaveModelToRobloxDialog(IDispatch* dispatch, CWnd* parent)
    : CSaveToRobloxDialog(dispatch, applicationBaseUrl() + "/UI/Save.aspx?type=Model", parent) {}
