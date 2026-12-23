// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <shlwapi.h>
#include <atlutil.h>
#include <atlstr.h>
#include "util/Http.h"

bool RBX::Http::isScript(const char* url)
{
    ATL::CUrl parsed;
    parsed.CrackUrl(url);
    ATL::ATL_URL_SCHEME scheme = parsed.GetScheme();
    if (scheme == ATL::ATL_URL_SCHEME_FTP || (scheme > ATL::ATL_URL_SCHEME_GOPHER && scheme <= ATL::ATL_URL_SCHEME_HTTPS))
        return false;
    ATL::CString text(url);
    if (text.Find("javascript:") == 0)
        return true;
    if (text.Find("jscript:") == 0)
        return true;
    return false;
}
