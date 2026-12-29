// AboutRobloxDialog.cpp
// The About Roblox dialog.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CAboutRobloxDialog.h"
#include "RobloxResource.h"
#include "VersionInfo.h"
#include <GLG3D/GLCaps.h>

// Fills the dialog with the version and system information.
void CAboutRobloxDialog::DoDataExchange(CDataExchange* pDX)
{
	if (!pDX->m_bSaveAndValidate)
	{
		CVersionInfo version;
		CString filename;
		AfxGetModuleShortFileName(AfxGetApp()->m_hInstance, filename);
		version.Load(filename);
		CString product = version.GetFileVersionAsString();
		DDX_DHtml_ElementText(pDX, "Version", DISPID_IHTMLELEMENT_INNERHTML, product);
		std::string info;
		G3D::System::describeSystem(info);
		DDX_DHtml_ElementText(pDX, "systemInfo", DISPID_IHTMLELEMENT_INNERHTML, CString(info.c_str()));
		if (glGetString(GL_VENDOR))
		{
			CString gl = G3D::GLCaps::glVersion().c_str();
			DDX_DHtml_ElementText(pDX, "glVersion", DISPID_IHTMLELEMENT_INNERHTML, gl);
			CString driver = G3D::GLCaps::driverVersion().c_str();
			DDX_DHtml_ElementText(pDX, "driverVersion", DISPID_IHTMLELEMENT_INNERHTML, driver);
			CString vendorText = G3D::GLCaps::vendor().c_str();
			DDX_DHtml_ElementText(pDX, "vendor", DISPID_IHTMLELEMENT_INNERHTML, vendorText);
			CString rendererText = G3D::GLCaps::renderer().c_str();
			DDX_DHtml_ElementText(pDX, "renderer", DISPID_IHTMLELEMENT_INNERHTML, rendererText);
		}
		else
		{
			CComPtr<IHTMLElement> element;
			if (GetElement("glInfo", &element) == S_OK)
			{
				CComPtr<IHTMLStyle> style;
				element->get_style(&style);
				style->put_display(CComBSTR("none"));
			}
		}
	}
}

IMPLEMENT_DYNCREATE(CAboutRobloxDialog, CRobloxDHtmlDialog)

BEGIN_MESSAGE_MAP(CAboutRobloxDialog, CRobloxDHtmlDialog)
END_MESSAGE_MAP()

BEGIN_DHTML_EVENT_MAP(CAboutRobloxDialog)
DHTML_EVENT_ONCLICK("ButtonOK", OnClickedButtonOK)
END_DHTML_EVENT_MAP()

CAboutRobloxDialog::CAboutRobloxDialog(CWnd* parent) : CRobloxDHtmlDialog(IDD_ABOUTBOX, IDR_HTML_ABOUT, parent)
{
	SetHostFlags(m_dwHostFlags | 0x01844007);
}

CAboutRobloxDialog::~CAboutRobloxDialog() {}

BOOL CAboutRobloxDialog::OnInitDialog()
{
	CRobloxDHtmlDialog::OnInitDialog();
	return TRUE;
}

void CAboutRobloxDialog::OnDocumentComplete(LPDISPATCH browser, LPCTSTR location)
{
	CDHtmlDialog::OnDocumentComplete(browser, location);
	UpdateData(FALSE);
}

HRESULT CAboutRobloxDialog::OnClickedButtonOK(IHTMLElement*)
{
	OnOK();
	return S_OK;
}

#include "CSaveToRobloxDialog.h"
#include <exdispid.h>

BEGIN_MESSAGE_MAP(CSaveToRobloxDialog, CRobloxDHtmlDialog)
END_MESSAGE_MAP()
BEGIN_EVENTSINK_MAP(CSaveToRobloxDialog, CRobloxDHtmlDialog)
ON_EVENT(CSaveToRobloxDialog, 102, DISPID_WINDOWCLOSING, WindowClosing, VTS_BOOL VTS_PBOOL)
END_EVENTSINK_MAP()
BEGIN_DHTML_EVENT_MAP(CSaveToRobloxDialog)
END_DHTML_EVENT_MAP()

CSaveToRobloxDialog::CSaveToRobloxDialog(IDispatch* dispatch, const char* location, CWnd* parent)
    : CRobloxDHtmlDialog(IDD_SAVETOROBLOX, location, parent)
{
	SetExternalDispatch(dispatch);
}

CSaveToRobloxDialog::~CSaveToRobloxDialog() {}

// Treats closing the page as OK or Cancel according to the page's result field.
void CSaveToRobloxDialog::WindowClosing(BOOL, VARIANT_BOOL* cancel)
{
	*cancel = -1;
	CString result;
	DDX_DHtml_ElementText("DialogResult", DISPID_A_VALUE, result, TRUE);
	if (result.Compare("") != 0 && atoi(result) == 1)
		OnOK();
	else
		OnCancel();
}
