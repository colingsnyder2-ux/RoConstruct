// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string
#include <afx.h>
#include <string>

CString applicationBaseUrl();

std::string loginRenewalUrl()
{
    std::string url(applicationBaseUrl());
    url += "/Game/KeepAlivePinger.ashx";
    return url;
}
