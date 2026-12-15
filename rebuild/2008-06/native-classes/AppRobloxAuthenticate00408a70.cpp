// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-noinline-pcxstr-isempty /I{headers}/std-noinline-string
// 00408a70 CApp::RobloxAuthenticate (IApp slot, ?RobloxAuthenticate@CApp@@UAGJPA_W0@Z). Real StandardOut / ATL CUrl / CString headers.
// INFERRED: HttpAuthenticator = the 0x1c-byte (std::string host) object built by 004097a0 (ctor(host)), 004097c0 (authenticate(user, ticket) -> std::string) and 0068b7e0 (dtor).
#include <afx.h>
#include <atlutil.h>
#include <exception>
#include <string>
#include "CApp2008.h"
#include "util/StandardOut.h"

long reportWorkspaceSiteError(const _GUID& guid, const std::exception& e);   // 00429360
CString applicationBaseUrl();                                                 // 004060d0

struct HttpAuthenticator {
    HttpAuthenticator(const char* host);       // 004097a0
    ~HttpAuthenticator();                      // 0068b7e0
    std::string authenticate(const char* url, const char* ticket);   // 004097c0
    std::string host;
};

STDMETHODIMP CApp::RobloxAuthenticate(BSTR url, BSTR ticket)
{
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "CApp::RobloxAuthenticate %s %s",
        (LPCSTR)CString(url), (LPCSTR)CString(ticket));
    try {
        ATL::CUrl cracked;
        cracked.CrackUrl(applicationBaseUrl());
        HttpAuthenticator auth(cracked.GetHostName());
        auth.authenticate(CString(url), CString(ticket));
    }
    catch (std::exception& e) {
        return reportWorkspaceSiteError(CLSID_App, e);
    }
    return S_OK;
}
// NOT BYTE-EXACT 568 vs 590 B: same flow; target keeps the std::string/CString temporaries and logger shared_ptr in a different frame layout (first divergence 00408a9f), tried implicit dtor and throw() (569 B).
