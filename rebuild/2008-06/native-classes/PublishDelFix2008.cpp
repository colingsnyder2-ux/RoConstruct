// PublishDelFix2008: server-exact CPublishAsPlaceDialog scalar deleting dtor (2008-06 0044f5a0, 30B, 100% masked).
// Minimal TU: Publish ctor only, with CSaveToRobloxDialog dtor declared-only (not defined here), so the
// synthesized ??_G is the trivial wrapper calling the out-of-line dtor like the original. In the
// SaveToRoblox TU the CSave dtor definition is visible/inlined, folding ??_G/??_E into a non-trivial
// 43B copy; that obj's deleting-dtor symbols are renamed (byte patch) in the n50 swap copy.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-noinline-pcxstr
#include "CSaveToRobloxDialog.h"

CString applicationBaseUrl();

CPublishAsPlaceDialog::CPublishAsPlaceDialog(IDispatch* dispatch, CWnd* parent)
    : CSaveToRobloxDialog(dispatch, applicationBaseUrl() + "/IDE/Upload.aspx", parent) {}
