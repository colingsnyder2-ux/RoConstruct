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

#include "CSettingsDialog.h"
#include "v8datamodel/GlobalSettings.h"
#include "v8datamodel/Selection.h"
#include "v8tree/ServiceFind.h"

IMPLEMENT_DYNCREATE(CSettingsDialog, CDialog)
IMPLEMENT_DYNCREATE(CSettingsExplorer, CInstanceExplorer)

BEGIN_MESSAGE_MAP(CSettingsDialog, CDialog)
ON_BN_CLICKED(IDC_RESETSETTINGS, &CSettingsDialog::OnResetSettings)
END_MESSAGE_MAP()

CSettingsDialog::CSettingsDialog(CWnd* parent) : CDialog(IDD_SETTINGS, parent), explorer(NULL) {}

CSettingsDialog::~CSettingsDialog() {}

// Deletes the stored settings and closes the dialog.
void CSettingsDialog::OnResetSettings()
{
	AfxMessageBox(IDS_RESETRESTARTREQUIRED, MB_ICONINFORMATION);
	RBX::GlobalSettings::singleton()->eraseSettingsStore();
	EndDialog(IDCANCEL);
}

// Builds the split view of settings tree and properties.
BOOL CSettingsDialog::OnInitDialog()
{
	if (!CDialog::OnInitDialog())
		return FALSE;
	if (!splitter.CreateStatic(this, 1, 2))
		return FALSE;
	if (!splitter.CreateView(
	        0, 0, const_cast<CRuntimeClass*>(&CSettingsExplorer::classCSettingsExplorer), CSize(200, 200), NULL))
		return FALSE;
	explorer = (CSettingsExplorer*)splitter.GetPane(0, 0);
	explorer->setRoot(RBX::GlobalSettings::singleton().get());
	propGrid.Create(CRect(0, 0, 0, 0), &splitter, splitter.IdFromRowCol(0, 1));
	RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(RBX::GlobalSettings::singleton().get());
	propGrid.setSelection(selection);
	{
		CRect rect;
		GetDlgItem(IDC_SETTINGSFRAME)->GetWindowRect(&rect);
		ScreenToClient(&rect);
		splitter.MoveWindow(&rect);
	}
	return TRUE;
}

// Warns, shows the settings dialog and saves the settings if accepted.
void showSettingsDialog(CWnd* parent)
{
	if (AfxMessageBox(IDS_SETTINGSWARNING, MB_OKCANCEL | MB_ICONEXCLAMATION) == IDOK)
	{
		CSettingsDialog dialog(parent);
		if (dialog.DoModal() == IDOK)
		{
			AfxMessageBox(IDS_RESTARTREQUIRED, MB_ICONINFORMATION);
			RBX::GlobalSettings::singleton()->saveState();
		}
	}
}

void CSettingsPropGrid::addProperty(
    const RBX::Reflection::ClassDescriptor* descriptor, const RBX::Reflection::PropertyDescriptor* property)
{
	if (property->owner != RBX::Instance::classDescriptor())
		CPropGrid::addProperty(descriptor, property);
}

void CSettingsExplorer::onEvent(const RBX::Instance* source, RBX::DescendantAdded event)
{
	if (dynamic_cast<RBX::GlobalSettings::Item*>(event.instance.get()))
		RBX::MarshaledListener<RBX::Instance, RBX::DescendantAdded>::onEvent(source, event);
}

void CSettingsExplorer::onEvent(const RBX::Instance* source, RBX::DescendantRemoving event)
{
	if (dynamic_cast<RBX::GlobalSettings::Item*>(event.instance.get()))
		RBX::MarshaledListener<RBX::Instance, RBX::DescendantRemoving>::onEvent(source, event);
}

#include "CChildFrame.h"
#include "CMainFrame.h"
#include "CRenderSettings.h"

IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWnd)

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWnd)
ON_WM_CREATE()
END_MESSAGE_MAP()

CChildFrame::~CChildFrame() {}

// Asks for an oversized window that clips its children.
BOOL CChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.x = cs.y = 0;
	cs.cx = cs.cy = 0x7fff;
	if (!CMDIChildWnd::PreCreateWindow(cs))
		return FALSE;
	cs.style |= WS_CLIPCHILDREN;
	return TRUE;
}

void CChildFrame::ActivateFrame(int nCmdShow)
{
	CMDIChildWnd::ActivateFrame(GetParent()->GetWindow(GW_CHILD) == this ? SW_SHOWMAXIMIZED : nCmdShow);
}

// Removes the system menu items for moving, sizing and restoring.
int CChildFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CMDIChildWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	m_hMenuShared = NULL;
	CMenu* menu = GetSystemMenu(FALSE);
	menu->RemoveMenu(SC_RESTORE, MF_BYCOMMAND);
	menu->RemoveMenu(SC_MINIMIZE, MF_BYCOMMAND);
	menu->RemoveMenu(SC_MAXIMIZE, MF_BYCOMMAND);
	menu->RemoveMenu(SC_MOVE, MF_BYCOMMAND);
	menu->RemoveMenu(SC_SIZE, MF_BYCOMMAND);
	CWnd* pane = GetDescendantWindow(AFX_IDW_PANE_FIRST, TRUE);
	pane->ModifyStyle(WS_BORDER, 0, 0);
	pane->ModifyStyleEx(WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED);
	return 0;
}

IMPLEMENT_DYNCREATE(CRbxChildFrame, CChildFrame)

BEGIN_MESSAGE_MAP(CRbxChildFrame, CChildFrame)
ON_WM_GETMINMAXINFO()
END_MESSAGE_MAP()

// Lets the frame extend past the screen edges in fullscreen mode.
void CRbxChildFrame::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
	Default();
	CMainFrame* frame = static_cast<CMainFrame*>(GetParentFrame());
	if (frame && frame->fullscreenMode && frame->GetCommandBars()->GetCount() == 0)
	{
		lpMMI->ptMaxSize.x += 40;
		lpMMI->ptMaxSize.y += 40;
		lpMMI->ptMaxTrackSize.x += 40;
		lpMMI->ptMaxTrackSize.y += 40;
	}
	if (!IsZoomed())
	{
		G3D::Vector2int16 size = CRenderSettings::singleton().getFullscreenSize();
		RECT rect = {0, 0, size.x, size.y};
		CalcWindowRect(&rect, 0);
		lpMMI->ptMaxTrackSize.x = rect.right - rect.left;
		lpMMI->ptMaxTrackSize.y = rect.bottom - rect.top;
	}
}

#include "CMultiPlayerPane.h"
#include "CChatPrompt.h"
#include <afxpriv.h>

CMultiPlayerPane::CMultiPlayerPane() : chatPrompt(0) {}

CMultiPlayerPane::~CMultiPlayerPane() {}

IMPLEMENT_DYNAMIC(CMultiPlayerPane, CWnd)
BEGIN_MESSAGE_MAP(CMultiPlayerPane, CWnd)
ON_WM_SIZE()
ON_WM_DESTROY()
END_MESSAGE_MAP()

// Resizes the chat prompt with the pane.
void CMultiPlayerPane::OnSize(UINT type, int width, int height)
{
	if (type != SIZE_MINIMIZED && chatPrompt)
		chatPrompt->MoveWindow(0, 0, width, height, TRUE);
	Default();
}

void CMultiPlayerPane::OnDestroy()
{
	chatPrompt = 0;
	CWnd::OnDestroy();
}

// Creates the pane and binds a chat prompt to the data model.
BOOL CMultiPlayerPane::initialize(CWnd* parent, RBX::DataModel* model)
{
	if (!CWnd::Create(0, 0, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), parent, 1002, 0))
		return FALSE;
	chatPrompt = static_cast<CChatPrompt*>(RUNTIME_CLASS(CChatPrompt)->CreateObject());
	if (!chatPrompt->Create(0, 0, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 1003, 0))
		return FALSE;
	chatPrompt->bind(model, parent);
	::SendMessage(chatPrompt->m_hWnd, WM_INITIALUPDATE, 0, 0);
	return TRUE;
}
