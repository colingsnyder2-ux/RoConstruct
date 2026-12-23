// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
