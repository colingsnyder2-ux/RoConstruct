// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <afxwin.h>
#include "CContent.h"
#include "LogManager.h"
#include "util/Http.h"
#include "util/NativeContentProvider.h"

typedef char HttpSizeCheck[sizeof(RBX::Http) == 0x38 ? 1 : -1];

extern HRESULT validateWorkspaceSiteUrl(const wchar_t*);

HRESULT __stdcall CContent::Upload(BSTR url) {
    AFX_MANAGE_STATE(AfxGetAppModuleState());
    if (HRESULT hr = validateWorkspaceSiteUrl(url)) {
        CStringA msg;
        msg.Format("Untrusted Url: %s", CStringA(url));
        return LogManager::ReportCOMError(CLSID_Content, msg, hr);
    }
    try {
        std::string error;
        RBX::Http(CStringA(url)).post(stream, true, error);
    } catch (std::exception& e) {
        return LogManager::ReportExceptionAsCOMError(CLSID_Content, e);
    }
    return S_OK;
}

namespace RBX
{
	template const Name& Name::declare<sContentProvider>();
}

template boost::shared_ptr<RBX::ContentProvider> RBX::Creatable<RBX::Instance>::create<RBX::ContentProvider>();

template class boost::shared_ptr<RBX::ContentProvider>;
