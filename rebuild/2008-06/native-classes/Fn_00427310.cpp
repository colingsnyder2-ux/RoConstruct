// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-string
// 00427310 hand-written: loginRenewalUrl as its own unit (MFC CString, needs /D_AFXDLL)
#include <afx.h>
#include <string>

CString applicationBaseUrl();

std::string loginRenewalUrl()
{
//VARBEGIN
    std::string url(applicationBaseUrl());
    url += "/Game/KeepAlivePinger.ashx";
    return url;
//VAREND
}
