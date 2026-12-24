// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <afxwin.h>
#include "CContent.h"
#include "LogManager.h"
#include "util/Http.h"
#include "util/NativeContentProvider.h"
#include <guiddef.h>

typedef char HttpSizeCheck[sizeof(RBX::Http) == 0x38 ? 1 : -1];

extern HRESULT validateWorkspaceSiteUrl(const wchar_t*);

HRESULT __stdcall CContent::Upload(BSTR url)
{
	AFX_MANAGE_STATE(AfxGetAppModuleState());
	if (HRESULT hr = validateWorkspaceSiteUrl(url))
	{
		CStringA msg;
		msg.Format("Untrusted Url: %s", CStringA(url));
		return LogManager::ReportCOMError(CLSID_Content, msg, hr);
	}
	try
	{
		std::string error;
		RBX::Http(CStringA(url)).post(stream, true, error);
	}
	catch (std::exception& e)
	{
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

extern const IID IID_IContent = {0xd63f927a, 0x1170, 0x4239, {0x9c, 0x1d, 0x06, 0xe8, 0xa6, 0x58, 0xf3, 0x00}};
extern const CLSID CLSID_Content = {0x19821fdd, 0x546e, 0x4284, {0xa9, 0x25, 0xb2, 0xc5, 0xd7, 0xcc, 0x30, 0x84}};
