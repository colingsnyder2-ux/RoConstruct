// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-noinline-pcxstr
// 0041dcd0 validateWorkspaceSiteUrl, 0041dd40 validateWorkspaceSiteZone. Flags copied from the sibling WorkspaceInsertUrl.cpp:
// the target calls CString::operator PCXSTR through the mfc90 import (#910), so the noinline-pcxstr header is needed.
#include <afxwin.h>
#include "util/Http.h"
#include <urlmon.h>

HRESULT validateWorkspaceSiteUrl(const wchar_t* url)
{
    return RBX::Http::trustCheck(CString(url)) ? S_OK : E_FAIL;
}

HRESULT validateWorkspaceSiteZone(const wchar_t* url, DWORD zone)
{
    if (zone == URLZONE_UNTRUSTED) return E_FAIL;
    return validateWorkspaceSiteUrl(url);
}
