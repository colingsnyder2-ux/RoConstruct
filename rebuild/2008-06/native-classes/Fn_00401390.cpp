// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-dialog
// 00401390 hand-written from CAboutRobloxDialog.cpp
#include "CAboutRobloxDialog.h"
#include "VersionInfo.h"
#include <G3D/System.h>
#include <GLG3D/GLCaps.h>
#include <gl/gl.h>
#include <atlcomcli.h>
#include <mshtml.h>

IMPLEMENT_DYNCREATE(CAboutRobloxDialog, CRobloxDHtmlDialog)

BEGIN_MESSAGE_MAP(CAboutRobloxDialog, CRobloxDHtmlDialog)
END_MESSAGE_MAP()

BEGIN_DHTML_EVENT_MAP(CAboutRobloxDialog)
    DHTML_EVENT_ONCLICK("ButtonOK", OnClickedButtonOK)
END_DHTML_EVENT_MAP()

CAboutRobloxDialog::CAboutRobloxDialog(CWnd* parent)
    : CRobloxDHtmlDialog(117, 118, parent)
{
    SetHostFlags(m_dwHostFlags | 0x01844007);
}

CAboutRobloxDialog::~CAboutRobloxDialog()
{
}

void CAboutRobloxDialog::DoDataExchange(CDataExchange* pDX)
{
    if (!pDX->m_bSaveAndValidate) {
        CVersionInfo version;
        CString filename;
        AfxGetModuleShortFileName(AfxGetApp()->m_hInstance, filename);
        version.Load(filename);
        CString fileVersion = version.GetFileVersionAsString();
        DDX_DHtml_ElementText(pDX, "Version", DISPID_IHTMLELEMENT_INNERHTML, fileVersion);
        std::string info;
        G3D::System::describeSystem(info);
        DDX_DHtml_ElementText(pDX, "systemInfo", DISPID_IHTMLELEMENT_INNERHTML, CString(info.c_str()));
        if (glGetString(GL_VENDOR)) {
            CString glv = G3D::GLCaps::glVersion().c_str();
            DDX_DHtml_ElementText(pDX, "glVersion", DISPID_IHTMLELEMENT_INNERHTML, glv);
            CString drv = G3D::GLCaps::driverVersion().c_str();
            DDX_DHtml_ElementText(pDX, "driverVersion", DISPID_IHTMLELEMENT_INNERHTML, drv);
            CString ven = G3D::GLCaps::vendor().c_str();
            DDX_DHtml_ElementText(pDX, "vendor", DISPID_IHTMLELEMENT_INNERHTML, ven);
            CString ren = G3D::GLCaps::renderer().c_str();
            DDX_DHtml_ElementText(pDX, "renderer", DISPID_IHTMLELEMENT_INNERHTML, ren);
        } else {
            CComPtr<IHTMLElement> element;
            if (GetElement("glInfo", &element) == S_OK) {
                CComPtr<IHTMLStyle> style;
                element->get_style(&style);
                style->put_display(CComBSTR("none"));
            }
        }
    }
}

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
