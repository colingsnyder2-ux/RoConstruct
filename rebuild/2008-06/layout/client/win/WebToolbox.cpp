// WebToolbox.cpp
// The embedded web page toolbox panel in Studio.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CWebToolbox.h"
#include "ApplicationBaseUrl.h"

IMPLEMENT_DYNCREATE(CWebToolbox, CSecureHtmlView)

BEGIN_MESSAGE_MAP(CWebToolbox, CHtmlView)
ON_WM_GETMINMAXINFO()
ON_WM_SETFOCUS()
ON_WM_MOUSEACTIVATE()
ON_WM_LBUTTONUP()
ON_WM_ACTIVATE()
END_MESSAGE_MAP()

CWebToolbox::CWebToolbox() {}

CWebToolbox::~CWebToolbox() {}

// Loads the toolbox web page.
void CWebToolbox::OnInitialUpdate()
{
	CSecureHtmlView::OnInitialUpdate();
	CString url = applicationBaseUrl() + "/IDE/ClientToolbox.aspx";
	Navigate(url);
}

// Returns focus to the owner window when activated.
void CWebToolbox::OnActivateView(BOOL activate, CView* activateView, CView* deactiveView)
{
	CSecureHtmlView::OnActivateView(activate, activateView, deactiveView);
	if (owner)
		owner->SetFocus();
}

// Exposes the script external object to the page.
HRESULT CWebToolbox::OnGetExternal(LPDISPATCH* dispatch)
{
	if (owner)
		owner->SetFocus();
	CComPtr<IDispatch> result = external;
	return result.CopyTo(dispatch);
}

// Sets browser host UI flags.
HRESULT CWebToolbox::OnGetHostInfo(DOCHOSTUIINFO* info)
{
	HRESULT hr = CSecureHtmlView::OnGetHostInfo(info);
	if (hr == S_OK)
		info->dwFlags |= 0x1844017;
	return hr;
}

// Returns focus to the owner window.
HRESULT CWebToolbox::OnDocWindowActivate(BOOL)
{
	if (owner)
		owner->SetFocus();
	return CSecureHtmlView::OnDocWindowActivate(FALSE);
}

// Returns focus to the owner window.
HRESULT CWebToolbox::OnFrameWindowActivate(BOOL)
{
	if (owner)
		owner->SetFocus();
	return CSecureHtmlView::OnFrameWindowActivate(FALSE);
}

void CWebToolbox::OnGetMinMaxInfo(MINMAXINFO* info)
{
	CSecureHtmlView::OnGetMinMaxInfo(info);
	info->ptMaxSize.y = 50;
}

// Passes focus on to the owner window.
void CWebToolbox::OnSetFocus(CWnd* oldWnd)
{
	CSecureHtmlView::OnSetFocus(oldWnd);
	if (owner)
		owner->SetFocus();
}

// Gives focus to the owner without activating the toolbox.
int CWebToolbox::OnMouseActivate(CWnd*, UINT, UINT)
{
	if (owner)
		owner->SetFocus();
	return MA_NOACTIVATE;
}

// Returns focus to the owner after a click.
void CWebToolbox::OnLButtonUp(UINT flags, CPoint point)
{
	CSecureHtmlView::OnLButtonUp(flags, point);
	if (owner)
		owner->SetFocus();
}

// Returns focus to the owner on activation.
void CWebToolbox::OnActivate(UINT state, CWnd* other, BOOL minimized)
{
	CSecureHtmlView::OnActivate(state, other, minimized);
	if (owner)
		owner->SetFocus();
}

// Opens a toolbox category page.
void CWebToolbox::showPage(int page)
{
    CString url;
    url.Format("%s/IDE/ClientToolbox.aspx?Category=%d", static_cast<LPCSTR>(applicationBaseUrl()), page);
    Navigate(static_cast<LPCSTR>(url));
}
