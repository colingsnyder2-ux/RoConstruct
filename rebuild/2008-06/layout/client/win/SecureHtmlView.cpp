// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CSecureHtmlView.h"
#include <mshtmdid.h>
#include <afxwin.h>
#include <atlutil.h>
#include "util/Http.h"
#include <G3D/format.h>

HRESULT __cdecl checkDialogUrl(const char* url);
bool __cdecl isAdSyndicator(const char* url);

IMPLEMENT_DYNAMIC(CSecureHtmlView, CHtmlView)

CSecureHtmlView::CSecureHtmlView()
{
	flag_f4 = false;
}

CSecureHtmlView::~CSecureHtmlView() {}

BOOL CSecureHtmlView::OnAmbientProperty(COleControlSite* site, DISPID dispid, VARIANT* var)
{
	if (dispid != DISPID_AMBIENT_DLCONTROL)
		return CHtmlView::OnAmbientProperty(site, dispid, var);
	if (flag_f4)
	{
		var->vt = VT_I4;
		var->lVal = DLCTL_DLIMAGES | DLCTL_VIDEOS | DLCTL_NO_JAVA | DLCTL_NO_RUNACTIVEXCTLS | DLCTL_NO_DLACTIVEXCTLS |
		            DLCTL_NO_FRAMEDOWNLOAD;
		return TRUE;
	}
	return CHtmlView::OnAmbientProperty(site, dispid, var);
}

BOOL CSecureHtmlView::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.lpszClass = AfxRegisterWndClass(CS_DBLCLKS, ::LoadCursor(NULL, IDC_ARROW), NULL, NULL);
	cs.style |= WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
	return CHtmlView::PreCreateWindow(cs);
}

void CSecureHtmlView::OnBeforeNavigate2(
    LPCTSTR url, DWORD flags, LPCTSTR targetFrameName, CByteArray& postedData, LPCTSTR headers, BOOL* cancel)
{
	CHtmlView::OnBeforeNavigate2(url, flags, targetFrameName, postedData, headers, cancel);
	if (strlen(targetFrameName) == 0 && checkDialogUrl(url) != S_OK && !isAdSyndicator(url))
		*cancel = TRUE;
}

CString applicationBaseUrl();

bool isAdSyndicator(const char* address)
{
	ATL::CUrl parsed;
	parsed.CrackUrl(address);
	ATL::ATL_URL_SCHEME scheme = parsed.GetScheme();
	if (scheme != ATL::ATL_URL_SCHEME_FTP &&
	    (scheme <= ATL::ATL_URL_SCHEME_GOPHER || scheme > ATL::ATL_URL_SCHEME_HTTPS))
		return false;
	CString host(parsed.GetHostName());
	host.MakeLower();
	static std::string query = static_cast<LPCSTR>(applicationBaseUrl() + "/IDE/IsAdSyndicator.ashx?site=%s");
	RBX::Http request(G3D::format(query.c_str(), static_cast<LPCSTR>(host)).c_str());
	try
	{
		std::string result;
		request.get(result);
		return result == "true";
	}
	catch (...)
	{
		return false;
	}
}
