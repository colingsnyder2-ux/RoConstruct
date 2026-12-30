// MainFrame.cpp
// Main MDI frame window, docking panes, command bars, fullscreen and toolbar color selector.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "RobloxResource.h"
#include "CRenderSettings.h"
#include "util/DxUserInput.h"
#include "OgreRbx/VisualEngine.h"
#include "OgreRbx/RbxSceneManager.h"
#include "OgreRbx/RbxEntity.h"
#include "OgreRbx/RbxSceneNode.h"
#include <OgreRenderWindow.h>
#include "v8datamodel/DataModel.h"
#include "RbxGraphics/AdornRbxGfx.h"
#include "Network/CrashReporter.h"
#include "CWorkspace.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/UserController.h"
#include "CRobloxView.h"
#include <OgreAnimation.h>
#include <OgreStringConverter.h>
#include <G3D/Log.h>
#include "RenderLib/RenderSpecData.h"
#include <GLG3D/Win32Window.h>
#include <GLG3D/DXCaps.h>
#include "rbxview/ViewG3D.h"
#include "AppDraw/AdornG3D.h"
#include "v8datamodel/Workspace.h"
#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include "v8tree/ServiceFind.h"
#include "util/Rect.h"
#include "util/scopedassign.h"
#include "v8datamodel/ToolsPart.h"
#include "util/FileSystem.h"
#include "CRobloxControlColorSelector.h"
#include "CSelectionTreeCtrl.h"
#include "COutputView.h"
#include "v8datamodel/Accoutrement.h"
#include "DHTMLWindow.h"
#include "CRobloxApp.h"
#include "CRobloxReportView.h"
#include "RBXImage.h"
#include "VersionInfo.h"
#include <direct.h>
#include <boost/iostreams/copy.hpp>
#include "script/ScriptContext.h"
#include "v8xml/SerializerV2.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "CRobloxDHtmlDialog.h"
#include "util/LDrawParser.h"
#include "CameraCommands.h"
#include "ClipboardVerbs.h"
#include "InsertObject.h"
#include "CBrowserDoc.h"

#ifndef _XTP_EXCLUDE_CALENDAR
#define _XTP_EXCLUDE_CALENDAR // only the one Calendar TU needs xtp_wm_* initializers
#endif

class CPatchedControlComboBox : public CXTPControlComboBox {
    DECLARE_XTP_CONTROL(CPatchedControlComboBox)
protected:
    virtual BOOL Compare(CXTPControl* pOther);
public:
	CPatchedControlComboBox(void);
};

// Explorer pane view (docking pane 0xc2). CRuntimeClass 008107e0 = {"CWrapperView", 0x188, 0xffff,
// CreateObject 00430010, base getter -> CView}. Constructor 0042eb40: CView() (mfc90 #588),
// vptr 00810a9c, CSelectionTreeCtrl (00425c90, 0x130 bytes) at +0x58 = sizeof(CView).
// Implemented in the original CMainFrame translation unit (RUNTIME_CLASS is inlined there).
class CWrapperView : public CView {
    DECLARE_DYNCREATE(CWrapperView)
protected:
    CWrapperView();                 // 0042eb40
    virtual void OnDraw(CDC*);
public:
    virtual BOOL OnCmdMsg(UINT, int, void*, AFX_CMDHANDLERINFO*);    // 0042ebc0 (slot 5)
    virtual BOOL PreCreateWindow(CREATESTRUCT&);                     // 0042eb90 (slot 27)
protected:
    virtual BOOL OnWndMsg(UINT, WPARAM, LPARAM, LRESULT*);           // 0042ec10 (slot 71)
public:
    CSelectionTreeCtrl tree;        // +0x58
};
#ifndef _XTP_EXCLUDE_CALENDAR
#define _XTP_EXCLUDE_CALENDAR // only the one Calendar TU needs xtp_wm_* initializers
#endif
// Original runtime class 008107c4; remaining virtual overrides unverified.
class MyXTPCommandBars : public CXTPCommandBars {
    DECLARE_DYNCREATE(MyXTPCommandBars)
protected:
    virtual CXTPToolBar* AddCustomBar(LPCTSTR, UINT, BOOL);
};

DEVMODEA* findDisplayMode(DEVMODEA* volatile result, const char* deviceName, int pixels);

// Switches the display resolution and window to fullscreen on the current monitor.
void CMainFrame::configureFullscreen()
{
	if (monitor == NULL)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "CMainFrame::ChangeResolution hm is NULL");
		return;
	}
	RBX::ScopedAssign<bool> changing(changingResolution, true);
	MONITORINFOEXA info;
	info.cbSize = sizeof(info);
	if (!GetMonitorInfoA(monitor, &info))
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "GetMonitorInfo failed");
		return;
	}
	G3D::Vector2int16 resolution = CRenderSettings::singleton().getFullscreenSize();
	DEVMODEA mode;
	DEVMODEA found;
	mode = *findDisplayMode(&found, info.szDevice, resolution.x * resolution.y);
	LONG result = ChangeDisplaySettingsExA(info.szDevice, &mode, NULL, CDS_FULLSCREEN, NULL);
	if (result == DISP_CHANGE_SUCCESSFUL)
	{
		ModifyStyle(WS_CAPTION | WS_THICKFRAME, 0, 0);
		CRect area = XTPMultiMonitor()->GetScreenArea(this);
		int cxBorder = GetSystemMetrics(SM_CXBORDER);
		int cyBorder = GetSystemMetrics(SM_CYBORDER);
		SetWindowPos(NULL, area.left - cxBorder, area.top - cyBorder, area.right - area.left + 2 * cxBorder,
		    area.bottom - area.top + 2 * cyBorder, SWP_NOZORDER);
	}
	else
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "ChangeDisplaySettings == %d", result);
	}
}

extern bool nativeLockC;

// Initializes window state and reads the layout lock setting from the registry.
CMainFrame::CMainFrame()
    : fullscreenMode(false),
      closedFullscreen(false),
      changingResolution(false),
      monitor(NULL),
      resource(NULL),
      gameLayout(false),
      gameLayoutLocked(false),
      splitter(NULL),
      propertyGrid(NULL),
      selectionCaption(NULL)
{
	{
		DWORD value = 0;
		ATL::CRegKey key;
		if (key.Open(HKEY_CURRENT_USER, "Software\\ROBLOX Corporation\\Roblox", KEY_READ) == ERROR_SUCCESS)
			key.QueryDWORDValue("OverrideLockViewGamelayout", value);
		DHTMLWindow::showAllowed = RBX::Accoutrement::writeUnlocked = nativeLockC = (value == 1);
	}
	std::string path = RBX::FileSystem::getUserAppDataDirectory(true, NULL);
	if (path.size() > 0)
		text.Format("%s\\IDESettings.xml", path.c_str());
	RBX::FillTool::color.addListener(this);
	XTPImageManager()->InternalAddRef();
	dockingPanes.SetImageManager(XTPImageManager());
}

void CMainFrame::ActivateFrame(int nCmdShow)
{
	CFrameWnd::ActivateFrame(nCmdShow);
}

// Shows vertex memory use in the status bar.
void CMainFrame::OnUpdateIndicatorVarMemory(CCmdUI* ui)
{
	std::string value = RBX::Log::formatMem(G3D::VARArea::sizeOfAllVARAreasInMemory());
	CString text;
	text.Format("VAR %s", value.c_str());
	ui->SetText(text);
}

// Shows texture memory use in the status bar.
void CMainFrame::OnUpdateIndicatorTextureMemory(CCmdUI* ui)
{
	std::string value = RBX::Log::formatMem(G3D::Texture::sizeOfAllTexturesInMemory());
	CString text;
	text.Format("TEX %s", value.c_str());
	ui->SetText(text);
}

// Opens a color dialog and sets the fill color to the closest brick color.
void CMainFrame::OnMoreColors(NMHDR*, LRESULT*)
{
	G3D::Color3uint8 rgb(RBX::FillTool::color.get().color3());
	COLORREF color = RGB(rgb.r, rgb.g, rgb.b);
	CXTColorDialog dialog(color, color, CPS_XT_SHOW3DSELECTION, this);
	if (dialog.DoModal() == 1)
	{
		COLORREF selectedColor = dialog.GetColor();
		RBX::FillTool::color.set(RBX::BrickColor::closest(
		    G3D::Color3uint8(GetRValue(selectedColor), GetGValue(selectedColor), GetBValue(selectedColor))));
	}
}

// Registers a window class with the application icon for the main frame.
BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& create)
{
	if (!CMDIFrameWnd::PreCreateWindow(create))
		return FALSE;
	AfxGetModuleState();
	create.lpszClass = AfxRegisterWndClass(
	    0, 0, 0, ::LoadIcon(AfxFindResourceHandle(MAKEINTRESOURCE(IDR_MAINFRAME), RT_GROUP_ICON), MAKEINTRESOURCE(IDR_MAINFRAME)));
	return TRUE;
}

// Hides or restores the tabs and docking panes around print preview.
void CMainFrame::OnSetPreviewMode(BOOL preview, CPrintPreviewState* state)
{
	GetCommandBars()->OnSetPreviewMode(preview);
	tabClient.ShowWorkspace(preview ? FALSE : !gameLayout);
	dockingPanes.OnSetPreviewMode(preview);
	if (GetCommandBars())
		GetCommandBars()->OnSetPreviewMode(preview);
	CMDIFrameWnd::OnSetPreviewMode(preview, state);
}

// Locks the window into game layout and hides the editor controls.
void CMainFrame::OnLockPlayMode()
{
	if (!nativeLockC)
	{
		gameLayoutLocked = true;
		hideEditorChrome();
	}
}

IMPLEMENT_DYNCREATE(CWrapperView, CView)

CWrapperView::CWrapperView() {}

void CWrapperView::OnDraw(CDC*) {}

// Removes the sunken border from the view.
BOOL CWrapperView::PreCreateWindow(CREATESTRUCT& cs)
{
	if (!CView::PreCreateWindow(cs))
		return FALSE;
	cs.dwExStyle &= ~WS_EX_CLIENTEDGE;
	return TRUE;
}

// Commands the view does not handle go to the tree.
BOOL CWrapperView::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo)
{
	if (CView::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo))
		return TRUE;
	return tree.OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}

// The tree fills the view: created on WM_CREATE, resized on WM_SIZE.
BOOL CWrapperView::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	BOOL handled = CView::OnWndMsg(message, wParam, lParam, pResult);
	if (handled && *pResult)
		return TRUE;
	switch (message)
	{
		case WM_CREATE:
		{
			CRect rect(0, 0, 100, 100);
			if (!tree.Create(WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN, rect, this, 0))
			{
				*pResult = -1;
				return TRUE;
			}
			tree.ModifyStyleEx(0, WS_EX_CLIENTEDGE, SWP_FRAMECHANGED);
			return TRUE;
		}
		case WM_SIZE:
			if (tree.m_hWnd)
				tree.MoveWindow(0, 0, LOWORD(lParam), HIWORD(lParam), TRUE);
			return TRUE;
	}
	return handled;
}

// XTPWM_DOCKINGPANE_NOTIFY: create pane contents the first time they are shown.
LRESULT CMainFrame::OnDockingPaneNotify(WPARAM wParam, LPARAM lParam)
{
	if (wParam == XTP_DPN_SHOWWINDOW)
	{
		CXTPDockingPane* pane = (CXTPDockingPane*)lParam;
		if (!pane->IsValid())
		{
			switch (pane->GetID())
			{
				case IDS_PANE_PROPERTIES:
					if (!splitter || !splitter->m_hWnd)
					{
						splitter.reset(new CXTSplitterWnd);
						if (!splitter->CreateStatic(this, 2, 1, WS_CHILD | WS_VISIBLE, AFX_IDW_PANE_FIRST))
							return FALSE;
						selectionCaption.reset(new CSelectionCaption);
						if (!static_cast<CXTCaption*>(selectionCaption.get())
						        ->Create(splitter.get(), _T(""), 2, 0x10000201, CRect(0, 0, 0, 0),
						            splitter->IdFromRowCol(0, 0)))
							return -1;
						propertyGrid.reset(new CDataModelPropGrid);
						propertyGrid->Create(CRect(0, 0, 0, 0), splitter.get(), splitter->IdFromRowCol(1, 0), 0);
						propertyGrid->ShowToolBar(TRUE);
						propertyGrid->SetTheme(xtpGridThemeWhidbey);
						propertyGrid->ActiveDocView::refresh();
						splitter->SetRowInfo(0, 28, 0);
						splitter->SetSplitterStyle(XT_SPLIT_NOSIZE);
					}
					pane->Attach(splitter.get());
					return TRUE;
				case IDS_PANE_EXPLORER:
				{
					CWnd* view = pane->AttachView(this, RUNTIME_CLASS(CWrapperView));
					if (view && ::IsWindow(view->m_hWnd))
						view->SendMessage(WM_INITIALUPDATE);
					return TRUE;
				}
				case IDS_PANE_OUTPUT:
				{
					CWnd* view = pane->AttachView(this, RUNTIME_CLASS(CStandardOutputView));
					if (view && ::IsWindow(view->m_hWnd))
						view->SendMessage(WM_INITIALUPDATE);
					return TRUE;
				}
				case IDS_PANE_REPORT:
				{
					CWnd* view = pane->AttachView(this, RUNTIME_CLASS(CRobloxReportPaneView));
					if (view && ::IsWindow(view->m_hWnd))
						view->SendMessage(WM_INITIALUPDATE);
					return TRUE;
				}
				case IDS_PANE_TOOLBOX:
				{
					CWnd* view = pane->AttachView(this, RUNTIME_CLASS(CWebToolbox));
					if (view && ::IsWindow(view->m_hWnd))
						view->SendMessage(WM_INITIALUPDATE);
					return TRUE;
				}
			}
		}
		else
			return TRUE;
	}
	return FALSE;
}

// WM_XTP_CREATECOMMANDBAR: the "Camera Positioning" popup becomes a tear-off bar.
int CMainFrame::OnCreateCommandBar(LPCREATEBARSTRUCT lpCreatePopup)
{
	if (lpCreatePopup->bPopup && _tcscmp(lpCreatePopup->lpcstrCaption, _T("Camera Positioning")) == 0)
	{
		CXTPPopupBar* popup = CXTPPopupBar::CreatePopupBar(GetCommandBars());
		popup->SetTearOffPopup(lpCreatePopup->lpcstrCaption, 1001, 400);
		lpCreatePopup->pCommandBar = popup;
		return TRUE;
	}
	return FALSE;
}

// WM_XTP_CREATECONTROL: Roblox's custom toolbar controls.
int CMainFrame::OnCreateControl(LPCREATECONTROLSTRUCT lpCreateControl)
{
	if (lpCreateControl->bToolBar)
	{
		CXTPToolBar* toolBar = DYNAMIC_DOWNCAST(CXTPToolBar, lpCreateControl->pCommandBar);
		if (!toolBar)
			return FALSE;
		if (lpCreateControl->nID == ID_EDIT_UNDO)
		{
			lpCreateControl->controlType = xtpControlSplitButtonPopup;
			return TRUE;
		}
		if (lpCreateControl->nID == ID_EDIT_REDO)
		{
			lpCreateControl->controlType = xtpControlSplitButtonPopup;
			return TRUE;
		}
		if (lpCreateControl->nID == ID_SCRIPTMEMORY)
		{
			lpCreateControl->pControl = (CXTPControl*)CXTPControlLabel::CreateObject();
			lpCreateControl->pControl->SetFlags(lpCreateControl->pControl->GetFlags() & ~xtpFlagManualUpdate);
			lpCreateControl->pControl->SetStyle(xtpButtonCaption);
			return TRUE;
		}
		if (lpCreateControl->nID == ID_SCRIPTTHREADS)
		{
			lpCreateControl->pControl = (CXTPControl*)CXTPControlLabel::CreateObject();
			lpCreateControl->pControl->SetFlags(lpCreateControl->pControl->GetFlags() & ~xtpFlagManualUpdate);
			lpCreateControl->pControl->SetStyle(xtpButtonCaption);
			return TRUE;
		}
		if (lpCreateControl->nID == ID_COMMANDLINE)
		{
			CXTPControlComboBox* combo = new CPatchedControlComboBox();
			combo->SetDropDownListStyle(TRUE);
			combo->SetCaption(_T("Command >"));
			combo->SetStyle(xtpButtonCaption);
			combo->SetFlags(xtpFlagControlStretched);
			lpCreateControl->pControl = combo;
			return TRUE;
		}
		if (lpCreateControl->nID == ID_TOOL_FILLCOLOR)
		{
			CXTPControlPopupColor* popupColor = (CXTPControlPopupColor*)CXTPControlPopupColor::CreateObject();
			CXTPPopupBar* colorBar = CXTPPopupToolBar::CreatePopupToolBar(GetCommandBars());
			popupColor->SetCommandBar(colorBar);
			colorBar->GetControls()->Add(new CRobloxControlColorSelector(), ID_COLORSELECTOR);
			colorBar->SetTearOffPopup(_T("Color"), 0x3ed, FALSE);
			colorBar->EnableCustomization(TRUE);
			colorBar->InternalRelease();
			lpCreateControl->pControl = popupColor;
			return TRUE;
		}
	}
	return FALSE;
}

// XTP customization command: the toolkit's stock customize sheet.
void CMainFrame::OnCustomize()
{
	CXTPCommandBars* commandBars = GetCommandBars();
	if (commandBars)
	{
		CXTPCustomizeSheet sheet(commandBars);
		CXTPCustomizeOptionsPage options(&sheet);
		sheet.AddPage(&options);
		CXTPCustomizeCommandsPage* commands = sheet.GetCommandsPage();
		commands->AddCategories(IDR_ROBLOXTYPE);
		commands->InsertAllCommandsCategory();
		commands->InsertBuiltInMenus(IDR_ROBLOXTYPE);
		commands->InsertNewMenuCategory();
		sheet.DoModal();
	}
}

// Creates the docking pane if needed, then shows and focuses it.
void CMainFrame::showDockPane(int id, CRect bounds, XTPDockingPaneDirection direction)
{
	CXTPDockingPane* pane = dockingPanes.FindPane(id);
	if (!pane)
		pane = dockingPanes.CreatePane(id, bounds, direction, NULL);
	dockingPanes.ShowPane(pane, TRUE);
	pane->SetFocus();
}

void CMainFrame::OnUpdateAlwaysEnable(CCmdUI* ui)
{
	ui->Enable(TRUE);
}

void CMainFrame::OnUpdateViewGameLayout(CCmdUI* ui)
{
	ui->SetCheck(gameLayout);
}

void CMainFrame::OnUpdateViewFullScreen(CCmdUI* ui)
{
	ui->SetCheck(fullscreenMode);
}

void CMainFrame::OnViewExplorer()
{
	showDockPane(IDS_PANE_EXPLORER, CRect(0, 0, 250, 300), xtpPaneDockRight);
}

void CMainFrame::OnViewToolbox()
{
	showDockPane(IDS_PANE_TOOLBOX, CRect(0, 0, 280, 400), xtpPaneDockLeft);
}

void CMainFrame::OnViewOutput()
{
	showDockPane(IDS_PANE_OUTPUT, CRect(0, 0, 640, 200), xtpPaneDockBottom);
}

void CMainFrame::OnViewReport()
{
	showDockPane(IDS_PANE_REPORT, CRect(0, 0, 150, 400), xtpPaneDockLeft);
}

void CMainFrame::OnUpdateIndicatorBlank(CCmdUI* ui)
{
	ui->SetText("");
}

// Toggles between the game layout and the editor layout.
void CMainFrame::OnViewGameLayout()
{
	if (gameLayout)
		showEditorChrome(false);
	else
		hideEditorChrome();
}

void CMainFrame::OnViewFullScreen()
{
	setFullscreen(!fullscreenMode);
}

// Shows the properties pane, placing it relative to the explorer when first created.
void CMainFrame::OnViewProperties()
{
	bool missing = dockingPanes.FindPane(IDS_PANE_PROPERTIES) == NULL;
	showDockPane(IDS_PANE_PROPERTIES, CRect(0, 0, 250, 300), xtpPaneDockRight);
	if (missing)
	{
		CXTPDockingPane* relative = dockingPanes.FindPane(IDS_PANE_EXPLORER);
		if (relative)
		{
			CXTPDockingPaneBase* base = relative;
			CXTPDockingPane* pane = dockingPanes.FindPane(IDS_PANE_PROPERTIES);
			dockingPanes.DockPane(pane, xtpPaneDockBottom, base);
		}
	}
}

// Enters or leaves fullscreen, saving or restoring the window placement.
void CMainFrame::setFullscreen(bool value)
{
	RECT rect;
	if (fullscreenMode != value)
	{
		fullscreenMode = value;
		if (value)
		{
			::GetWindowRect(m_hWnd, &windowPosition.rcNormalPosition);
			::CopyRect(&rect, &windowPosition.rcNormalPosition);
			configureFullscreen();
		}
		else
		{
			restoreFullscreen();
			::CopyRect(&rect, &windowPosition.rcNormalPosition);
			if (!::IsRectEmpty(&rect))
				SetWindowPos(NULL, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, SWP_NOOWNERZORDER | SWP_SHOWWINDOW | SWP_FRAMECHANGED);
		}
		RecalcLayout(TRUE);
	}
}

namespace
{
	struct ResolutionGuard
	{
		bool* value;
		bool old;

		ResolutionGuard(bool& target) : value(&target), old(target)
		{
			target = true;
		}

		~ResolutionGuard()
		{
			*value = old;
		}
	};
}

// Restores the desktop resolution after fullscreen.
void CMainFrame::restoreFullscreen()
{
	ResolutionGuard guard(changingResolution);
	if (!monitor)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "CMainFrame::RestoreResolution hm is NULL");
		return;
	}
	MONITORINFOEXA info;
	info.cbSize = sizeof(info);
	if (::GetMonitorInfoA(monitor, &info))
	{
		ShowWindow(SW_HIDE);
		LONG result = ::ChangeDisplaySettingsExA(info.szDevice, NULL, NULL, 0, NULL);
		if (result)
			RBX::StandardOut::singleton()->print(
			    RBX::MESSAGE_ERROR, "CMainFrame::RestoreResolution ChangeDisplaySettings == %d", result);
	}
	ModifyStyle(0, WS_CAPTION | WS_THICKFRAME, 0);
}

// Reapplies fullscreen when the window is activated.
void CMainFrame::OnActivate(UINT state, CWnd* other, BOOL minimized)
{
	CFrameWnd::OnActivate(state, other, minimized);
	if (fullscreenMode && !changingResolution && state)
	{
		configureFullscreen();
		ShowWindow(SW_RESTORE);
	}
}

// Restores the resolution and minimizes when the application loses focus.
void CMainFrame::OnActivateApp(BOOL active, DWORD)
{
	Default();
	if (fullscreenMode && !changingResolution && !active)
	{
		restoreFullscreen();
		ShowWindow(SW_SHOWMINNOACTIVE);
	}
}

// Blocks moving and resizing while fullscreen.
void CMainFrame::OnWindowPosChanging(WINDOWPOS* position)
{
	Default();
	if (fullscreenMode && !changingResolution)
		position->flags |= SWP_NOSIZE | SWP_NOMOVE;
}

// Limits window position and size in fullscreen and game layout.
void CMainFrame::OnGetMinMaxInfo(MINMAXINFO* info)
{
	Default();
	if (fullscreenMode)
	{
		info->ptMaxPosition.x = 0;
		info->ptMaxPosition.y = 0;
	}
	if (!changingResolution && !fullscreenMode && gameLayout)
	{
		G3D::Vector2int16 size = CRenderSettings::singleton().getFullscreenSize();
		RECT rect = {0, 0, size.x, size.y};
		CalcWindowRect(&rect, 0);
		info->ptMaxSize.x = info->ptMaxTrackSize.x = rect.right - rect.left;
		info->ptMaxSize.y = info->ptMaxTrackSize.y = rect.bottom - rect.top;
	}
}

// Saves fullscreen and window placement before closing.
void CMainFrame::OnDestroy()
{
	int fullscreen = fullscreenMode || closedFullscreen ? 1 : 0;
	AfxGetApp()->WriteProfileInt("Settings", "fullscreen", fullscreen);
	if (fullscreenMode)
		restoreFullscreen();
	else
		windowPosition.SaveWindowPos(this, "CMainFrameV2", NULL);
	if (gameLayout)
		initializeToolbars(false);
	CMDIFrameWnd::OnDestroy();
	tabClient.Detach();
}

// Saves the editor layout and hides its chrome for the game layout.
void CMainFrame::hideEditorChrome()
{
	if (!gameLayout)
	{
		CXTPPropExchangeXMLNode exchange(FALSE, NULL, "IDE");
		if (exchange.OnBeforeExchange())
		{
			exchangeLayout(&exchange, TRUE);
			exchange.SaveToFile(static_cast<LPCTSTR>(text), TRUE);
		}
		status.ShowWindow(SW_HIDE);
		tabClient.ShowWorkspace(FALSE);
		GetCommandBars()->RemoveAll();
		dockingPanes.DestroyAll();
		RecalcLayout(TRUE);
		gameLayout = true;
	}
}

// Saves or loads command bars, shortcuts and options.
void CMainFrame::exchangeLayout(CXTPPropExchange* px, int mode)
{
	CXTPCommandBars* bars = GetCommandBars();
	XTP_COMMANDBARS_PROPEXCHANGE_PARAM options;
	options.bSerializeControls = mode;
	options.bLoadSilent = TRUE;
	CXTPPropExchangeSection commandBars(px->GetSection("CommandBars"));
	bars->DoPropExchange(&commandBars, &options);
	CXTPPropExchangeSection shortcuts(px->GetSection("Shortcuts"));
	bars->GetShortcutManager()->DoPropExchange(&shortcuts);
	CXTPPropExchangeSection settings(px->GetSection("Options"));
	bars->GetCommandBarsOptions()->DoPropExchange(&settings, TRUE);
	CXTPPropExchangeSection docking(px->GetSection("DockingPane"));
	dockingPanes.DoPropExchange(&docking);
}

// Picks the display mode closest to a pixel count with the current aspect, depth and refresh rate.
DEVMODEA* findDisplayMode(DEVMODEA* volatile result, const char* deviceName, int pixels)
{
	DEVMODEA* const best = result;
	DEVMODEA mode;
	memset(&mode, 0, sizeof(mode));
	mode.dmSize = sizeof(DEVMODEA);
	if (!EnumDisplaySettingsExA(deviceName, ENUM_CURRENT_SETTINGS, &mode, 0))
		RBX::StandardOut::singleton()->print(
		    RBX::MESSAGE_ERROR, "EnumDisplaySettings failed. GetLastError() == %d", GetLastError());
	double aspect = static_cast<double>(mode.dmPelsWidth) / static_cast<double>(mode.dmPelsHeight);
	*best = mode;
	DWORD i = 0;
	while (EnumDisplaySettingsExA(deviceName, i, &mode, 0))
	{
		++i;
		if (fabs(aspect - static_cast<double>(mode.dmPelsWidth) / static_cast<double>(mode.dmPelsHeight)) * (1.0 / aspect) <= 0.1 &&
		    best->dmBitsPerPel == mode.dmBitsPerPel && best->dmDisplayFrequency == mode.dmDisplayFrequency &&
		    abs(pixels - static_cast<int>(mode.dmPelsWidth * mode.dmPelsHeight)) <
		        abs(pixels - static_cast<int>(best->dmPelsWidth * best->dmPelsHeight)))
			*best = mode;
	}
	best->dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
	return best;
}

// Restores the editor status bar, toolbars and saved layout.
void CMainFrame::showEditorChrome(bool loadIcons)
{
	if (gameLayout && !gameLayoutLocked)
	{
		status.ShowWindow(SW_SHOW);
		initializeToolbars(loadIcons);
		tabClient.ShowWorkspace(TRUE);
		CXTPPropExchangeXMLNode exchange(TRUE, NULL, "IDE");
		if (exchange.LoadFromFile(static_cast<LPCTSTR>(text)))
			exchangeLayout(&exchange, TRUE);
		else
		{
			OnViewExplorer();
			OnViewProperties();
		}
		gameLayout = false;
	}
}

// Leaves fullscreen and game layout before closing.
void CMainFrame::OnClose()
{
	loginRenewer.reset();
	if (fullscreenMode)
	{
		setFullscreen(false);
		closedFullscreen = true;
	}
	else
		closedFullscreen = false;
	if (!gameLayout)
	{
		CXTPPropExchangeXMLNode exchange(FALSE, NULL, "IDE");
		if (exchange.OnBeforeExchange())
		{
			exchangeLayout(&exchange, TRUE);
			exchange.SaveToFile(static_cast<LPCTSTR>(text), TRUE);
		}
	}
	CFrameWnd::OnClose();
}

// Finds the monitor the window is on.
void CMainFrame::updateMonitor()
{
	monitor = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST);
	if (!monitor)
		RBX::StandardOut::singleton()->print(
		    RBX::MESSAGE_WARNING, "CMainFrameFrameWnd::getMonitorInfo MonitorFromWindow returned NULL");
}

IMPLEMENT_DYNAMIC(CMainFrame, CXTPMDIFrameWnd)

// Updates the color popup when the fill color changes.
void CMainFrame::onEvent(const RBX::FillToolColor*, RBX::BrickColor color)
{
	G3D::Color3uint8 rgb(color.color3());
	COLORREF value = RGB(rgb.r, rgb.g, rgb.b);
	CXTPControlPopupColor* popup =
	    static_cast<CXTPControlPopupColor*>(GetCommandBars()->FindControl(xtpControlPopup, ID_TOOL_FILLCOLOR, TRUE, TRUE));
	if (popup)
		popup->SetColor(value);
}

// Keeps the toolbar color selector in step with the fill color.
void CMainFrame::OnUpdateColorSelector(CCmdUI* ui)
{
	if (ui->m_pOther)
	{
		CXTPControls* controls = ((CXTPToolBar*)ui->m_pOther)->GetControls();
		int index = static_cast<int>(ui->m_nIndex);
		CRobloxControlColorSelector* control =
		    index >= 0 && index < controls->GetCount() ? (CRobloxControlColorSelector*)controls->GetAt(index) : NULL;
		G3D::Color3uint8 color(RBX::FillTool::color.get().color3());
		control->SetColor(RGB(color.r, color.g, color.b));
	}
	ui->Enable(TRUE);
}

void InitializeAllIcons(CXTPImageManager*);
UINT nativeStatusIndicators[] = {0, ID_INDICATOR_GAMETIME, ID_INDICATOR_FPS, ID_INDICATOR_DUTYCYCLE, ID_INDICATOR_TEXTUREMEMORY, ID_INDICATOR_VARMEMORY};

// Creates the status bar, command bars and docking panes.
int CMainFrame::OnCreate(LPCREATESTRUCT create)
{
	if (CMDIFrameWnd::OnCreate(create) == -1)
		return -1;
	if (!status.Create(this, WS_CHILD | WS_VISIBLE | CBRS_BOTTOM, AFX_IDW_STATUS_BAR))
		return 0;
	if (!status.SetIndicators(nativeStatusIndicators, 6))
		return 0;
	if (!InitCommandBars(const_cast<CRuntimeClass*>(&MyXTPCommandBars::classMyXTPCommandBars)))
		return -1;
	theme.SetTheme(xtThemeOffice2003);
	CXTPPaintManager::SetTheme(xtpThemeWhidbey);
	dockingPanes.InstallDockingPanes(this, true);
	dockingPanes.SetTheme(xtpPaneThemeVisualStudio2005);
	tabClient.Attach(this, FALSE);
	tabClient.GetPaintManager()->m_bShowIcons = FALSE;
	tabClient.EnableToolTips(xtpTabToolTipAlways);
	CXTPCommandBars* bars = GetCommandBars();
	if (!bars)
		return 0;
	bars->GetImageManager()->SetIcons(IDR_CAMERA, xtpImageNormal);
	dockingPanes.SetAlphaDockingContext(TRUE);
	dockingPanes.SetShowDockingContextStickers(TRUE);
	bars->GetCommandBarsOptions()->ShowKeyboardCues(xtpKeyboardCuesShowWindowsDefault);
	bars->GetToolTipContext()->SetStyle((XTPToolTipStyle)2);
	XTPImageManager()->InternalAddRef();
	bars->SetImageManager(XTPImageManager());
	XTPImageManager()->SetIcons(IDR_CAMERA, xtpImageNormal);
	gameLayout = true;
	showEditorChrome(true);
	InitializeAllIcons(XTPImageManager());
	updateMonitor();
	if (AfxGetApp()->GetProfileInt("Settings", "fullscreen", 0) == 1)
		setFullscreen(true);
	::PostMessageA(m_hWnd, WM_COMMAND, ID_TOOLS_REPORTCRASHES, 0);
	loginRenewer.reset(new LoginRenewer());
	return 0;
}

// Releases the held resource and stops listening to the fill color.
CMainFrame::~CMainFrame()
{
	if (resource)
	{
		reinterpret_cast<CCmdTarget*>(resource)->InternalRelease();
		resource = NULL;
	}
	RBX::FillTool::color.removeListener(this);
}

UINT nativeHiddenCommands[26] = {ID_FILE_NEW, ID_FILE_CLOSE, ID_FILE_SAVESELECTIONASMODEL, ID_FILE_PUBLISHSELECTION, ID_EDIT_CUT, ID_EDIT_CLEAR, ID_EDIT_DUPLICATE, ID_EDIT_LOCK,
    ID_EDIT_UNLOCKALL, 0x805d, 0x805e, AFX_IDW_TOOLBAR, XTP_ID_CUSTOMIZE, AFX_IDW_STATUS_BAR, ID_VIEW_TOOLBOXPANE, ID_VIEW_EXPLORER, ID_VIEW_PROPERTIES, ID_VIEW_OUTPUT, ID_VIEW_STARTPAGE, 0x803d, ID_FORMAT_GLUETOWELDS, ID_FORMAT_WELDTOSNAPS,
    0x8013, 0x8014, 0x8047, ID_WINDOW_NEW};

// Creates the menu bar and toolbars.
bool CMainFrame::initializeToolbars(bool loadIcons)
{
	CXTPCommandBars* bars = GetCommandBars();
	CXTPMenuBar* menu = bars->SetMenu("Menu Bar", IDR_MAINFRAME);
	if (!menu)
		return false;
	menu->SetFlags(0x1700, 0);
	CXTPToolBar* standard = bars->Add("Standard", xtpBarTop, NULL);
	if (!standard || !standard->LoadToolBar(IDR_MAINFRAME, loadIcons))
		return false;
	CXTPToolBar* mouse = bars->Add("Mouse", xtpBarTop, NULL);
	if (!mouse || !mouse->LoadToolBar(IDR_MOUSETOOLS, loadIcons))
		return false;
	CXTPToolBar* test = bars->Add("Test", xtpBarTop, NULL);
	if (!test || !test->LoadToolBar(IDR_RUN, loadIcons))
		return false;
	CXTPToolBar* camera = bars->Add("Camera", xtpBarTop, NULL);
	if (!camera || !camera->LoadToolBar(IDR_CAMERA, loadIcons))
		return false;
	CXTPToolBar* command = bars->Add("Command", xtpBarBottom, NULL);
	if (!command || !command->LoadToolBar(IDR_COMMANDBAR, loadIcons))
		return false;
	command->EnableDocking(0x73);
	command->SetVisible(FALSE);
	DockRightOf(test, standard);
	DockRightOf(mouse, test);
	bars->HideCommands(nativeHiddenCommands, 26);
	bars->GetCommandBarsOptions()->bAlwaysShowFullMenus = TRUE;
	CXTPCommandBar::s_nExpandDelay = 4500;
	bars->GetCommandBarsOptions()->bToolBarAccelTips = TRUE;
	return true;
}

void CMainFrame::OnViewStartPage()
{
	static_cast<CRobloxApp*>(AfxGetApp())->initializeEmptyDocument();
}

// Restores the saved window placement and shows the frame.
BOOL CMainFrame::showFrame(int command)
{
	windowPosition.LoadWindowPos(this, "CMainFrameV2", NULL);
	if (command)
		command = windowPosition.showCmd;
	return ShowWindow(command) != FALSE;
}

// INFERRED: handler names follow the command's menu or toolbar text.
BEGIN_MESSAGE_MAP(CMainFrame, CXTPMDIFrameWnd)
    ON_WM_ACTIVATE()
    ON_WM_GETMINMAXINFO()
    ON_WM_ACTIVATEAPP()
    ON_WM_CREATE()
    ON_COMMAND(XTP_ID_CUSTOMIZE, OnCustomize)
    ON_MESSAGE(XTPWM_DOCKINGPANE_NOTIFY, OnDockingPaneNotify)
    ON_WM_CLOSE()
    ON_WM_PAINT()
    ON_COMMAND(ID_VIEW_OUTPUT, OnViewOutput)
    ON_UPDATE_COMMAND_UI(ID_VIEW_OUTPUT, OnUpdateAlwaysEnable)
    ON_COMMAND(ID_VIEW_TOOLBOXPANE, OnViewToolbox)
    ON_UPDATE_COMMAND_UI(ID_VIEW_TOOLBOXPANE, OnUpdateAlwaysEnable)
    ON_COMMAND(ID_VIEW_EXPLORER, OnViewExplorer)
    ON_UPDATE_COMMAND_UI(ID_VIEW_EXPLORER, OnUpdateAlwaysEnable)
    ON_COMMAND(ID_VIEW_PROPERTIES, OnViewProperties)
    ON_UPDATE_COMMAND_UI(ID_VIEW_PROPERTIES, OnUpdateAlwaysEnable)
    ON_XTP_CREATECOMMANDBAR()
    ON_XTP_CREATECONTROL()
    ON_NOTIFY(CBN_XTP_EXECUTE, ID_COLORSELECTOR, OnColorSelector)
    ON_UPDATE_COMMAND_UI(ID_COLORSELECTOR, OnUpdateColorSelector)
    ON_NOTIFY(CBN_XTP_EXECUTE, XTP_IDS_CLR_MORE, OnMoreColors)
    ON_UPDATE_COMMAND_UI(XTP_IDS_CLR_MORE, OnUpdateAlwaysEnable)
    ON_WM_DESTROY()
    ON_COMMAND(ID_VIEW_STARTPAGE, OnViewStartPage)
    ON_UPDATE_COMMAND_UI(ID_VIEW_STARTPAGE, OnUpdateAlwaysEnable)
    ON_UPDATE_COMMAND_UI(ID_INDICATOR_GAMETIME, OnUpdateIndicatorBlank)
    ON_UPDATE_COMMAND_UI(ID_INDICATOR_FPS, OnUpdateIndicatorBlank)
    ON_UPDATE_COMMAND_UI(ID_INDICATOR_DUTYCYCLE, OnUpdateIndicatorBlank)
    ON_UPDATE_COMMAND_UI(ID_INDICATOR_VARMEMORY, OnUpdateIndicatorVarMemory)
    ON_UPDATE_COMMAND_UI(ID_INDICATOR_TEXTUREMEMORY, OnUpdateIndicatorTextureMemory)
    ON_COMMAND(ID_VIEW_LOCKPLAYMODE, OnLockPlayMode)
    ON_COMMAND(ID_TOOLS_SETTINGS, OnToolsSettings)
    ON_UPDATE_COMMAND_UI(ID_TOOLS_SETTINGS, OnUpdateAlwaysEnable)
    ON_COMMAND(ID_VIEW_REPORT, OnViewReport)
    ON_UPDATE_COMMAND_UI(ID_VIEW_REPORT, OnUpdateAlwaysEnable)
    ON_UPDATE_COMMAND_UI(ID_VIEW_GAMELAYOUT, OnUpdateViewGameLayout)
    ON_COMMAND(ID_VIEW_GAMELAYOUT, OnViewGameLayout)
    ON_COMMAND(ID_VIEW_FULLSCREEN, OnViewFullScreen)
    ON_UPDATE_COMMAND_UI(ID_VIEW_FULLSCREEN, OnUpdateViewFullScreen)
    ON_WM_WINDOWPOSCHANGING()
END_MESSAGE_MAP()

void CMainFrame::OnPaint()
{
	Default();
}

void showSettingsDialog(CWnd* parent);

void CMainFrame::OnToolsSettings()
{
	showSettingsDialog(this);
}

bool nativeLockC;

IMPLEMENT_DYNCREATE(MyXTPCommandBars, CXTPCommandBars)

// Creates a custom toolbar, limiting docking for one of them.
CXTPToolBar* MyXTPCommandBars::AddCustomBar(LPCTSTR caption, UINT id, BOOL tearOff)
{
	CXTPToolBar* bar = CXTPCommandBars::AddCustomBar(caption, id, tearOff);
	if (id == 0x3ed)
		bar->EnableDocking(xtpFlagFloating);
	return bar;
}

IMPLEMENT_XTP_CONTROL(CPatchedControlComboBox, CXTPControlComboBox)

// Treats combo boxes as equal only if their item counts match too.
BOOL CPatchedControlComboBox::Compare(CXTPControl* pOther)
{
	if (!CXTPControlComboBox::Compare(pOther))
		return FALSE;
	return GetCount() == ((CPatchedControlComboBox*)pOther)->GetCount();
}

CPatchedControlComboBox::CPatchedControlComboBox(void) : CXTPControlComboBox(NULL) {}

static bool loadIcon(CXTPImageManager* manager, UINT id, const char* name, XTPImageState state)
{
	HINSTANCE module = AfxFindResourceHandle(name, "PNG");
	if (!module)
		return false;
	HRSRC resource = FindResource(module, name, "PNG");
	if (!resource)
		return false;
	HGLOBAL data = LoadResource(module, resource);
	if (!data)
		return false;
	const unsigned char* bytes = static_cast<const unsigned char*>(LockResource(data));
	if (!bytes)
		return false;
	G3D::GImage decoded(bytes, SizeofResource(module, resource), G3D::GImage::PNG);
	for (int x = 0; x < decoded.width; ++x)
		for (int y = 0; y < decoded.height; ++y)
			std::swap(decoded.pixel4()[y * decoded.width + x].r, decoded.pixel4()[y * decoded.width + x].b);
	RBXImage bitmap;
	if (!bitmap.Create(decoded.width, decoded.height, decoded.channels * 8, decoded.channels == 4))
		return false;
	bitmap.GetWidth();
	G3D::Color4uint8* pixels = decoded.pixel4();
	for (int y = 0; y < decoded.height; ++y)
	{
		void* destination = bitmap.GetPixelAddress(0, y);
		const G3D::Color4uint8* row = pixels + y * decoded.width;
		memcpy(destination, row, decoded.width * sizeof(G3D::Color4uint8));
	}
	bool ok = manager->SetIcon(CXTPImageManagerIconHandle((HBITMAP)bitmap), id, CSize(0), state) != FALSE;
	FreeResource(data);
	return ok;
}

static void SetIcon(CXTPImageManager* manager, UINT id, const char* name, int size)
{
	CString text;
	text.Format("\"%s_%d\"", name, size);
	if (loadIcon(manager, id, text.MakeUpper(), xtpImageNormal))
	{
		text.Format("\"%s_%d_D\"", name, size);
		loadIcon(manager, id, text.MakeUpper(), xtpImageDisabled);
		text.Format("\"%s_%d_H\"", name, size);
		loadIcon(manager, id, text.MakeUpper(), xtpImageHot);
	}
}

// Replaces the stop, home and refresh toolbar icons.
void __cdecl InitializeIcons(CXTPImageManager* manager)
{
	manager->RemoveIcon(ID_BROWSER_STOP);
	SetIcon(manager, ID_BROWSER_STOP, "stop", 16);
	SetIcon(manager, ID_BROWSER_STOP, "stop", 32);

	manager->RemoveIcon(ID_BROWSER_HOME);
	SetIcon(manager, ID_BROWSER_HOME, "home_brown", 16);
	SetIcon(manager, ID_BROWSER_HOME, "home_brown", 32);

	manager->RemoveIcon(ID_BROWSER_REFRESH);
	SetIcon(manager, ID_BROWSER_REFRESH, "refresh_doc", 16);
	SetIcon(manager, ID_BROWSER_REFRESH, "refresh_doc", 32);

	manager->RemoveIcon(ID_BROWSER_BACK);
	SetIcon(manager, ID_BROWSER_BACK, "arrowleft_green", 16);
	SetIcon(manager, ID_BROWSER_BACK, "arrowleft_green", 32);

	manager->RemoveIcon(ID_BROWSER_FORWARD);
	SetIcon(manager, ID_BROWSER_FORWARD, "arrowright_green", 16);
	SetIcon(manager, ID_BROWSER_FORWARD, "arrowright_green", 32);
}

// Replaces all toolbar icons with the application's own.
void __cdecl InitializeAllIcons(CXTPImageManager* manager)
{
	InitializeIcons(manager);

	manager->RemoveIcon(ID_FILE_NEW);
	SetIcon(manager, ID_FILE_NEW, "new_document", 16);
	SetIcon(manager, ID_FILE_NEW, "new_document", 32);

	manager->RemoveIcon(ID_FILE_OPEN);
	SetIcon(manager, ID_FILE_OPEN, "open_document", 16);
	SetIcon(manager, ID_FILE_OPEN, "open_document", 32);

	manager->RemoveIcon(ID_FILE_SAVE);
	SetIcon(manager, ID_FILE_SAVE, "save", 16);
	SetIcon(manager, ID_FILE_SAVE, "save", 32);

	manager->RemoveIcon(ID_EDIT_UNDO);
	SetIcon(manager, ID_EDIT_UNDO, "undo", 16);
	SetIcon(manager, ID_EDIT_UNDO, "undo", 32);

	manager->RemoveIcon(ID_EDIT_REDO);
	SetIcon(manager, ID_EDIT_REDO, "redo", 16);
	SetIcon(manager, ID_EDIT_REDO, "redo", 32);

	manager->RemoveIcon(ID_EDIT_CLEAR);
	SetIcon(manager, ID_EDIT_CLEAR, "delete_x", 16);
	SetIcon(manager, ID_EDIT_CLEAR, "delete_x", 32);

	manager->RemoveIcon(ID_EDIT_COPY);
	SetIcon(manager, ID_EDIT_COPY, "copy_clipboard", 16);
	SetIcon(manager, ID_EDIT_COPY, "copy_clipboard", 32);

	manager->RemoveIcon(ID_EDIT_CUT);
	SetIcon(manager, ID_EDIT_CUT, "cut_clipboard", 16);
	SetIcon(manager, ID_EDIT_CUT, "cut_clipboard", 32);

	manager->RemoveIcon(ID_EDIT_PASTE);
	SetIcon(manager, ID_EDIT_PASTE, "paste_clipboard", 16);
	SetIcon(manager, ID_EDIT_PASTE, "paste_clipboard", 32);

	manager->RemoveIcon(ID_TOOL_FILLCOLOR);
	SetIcon(manager, ID_TOOL_FILLCOLOR, "paintcan", 16);
	SetIcon(manager, ID_TOOL_FILLCOLOR, "paintcan", 32);

	manager->RemoveIcon(ID_TOOL_LOCK);
	SetIcon(manager, ID_TOOL_LOCK, "lock", 16);
	SetIcon(manager, ID_TOOL_LOCK, "lock", 32);

	manager->RemoveIcon(ID_EDIT_LOCK);
	SetIcon(manager, ID_EDIT_LOCK, "lock", 16);
	SetIcon(manager, ID_EDIT_LOCK, "lock", 32);

	manager->RemoveIcon(ID_EDIT_UNLOCKALL);
	SetIcon(manager, ID_EDIT_UNLOCKALL, "lock_open", 16);
	SetIcon(manager, ID_EDIT_UNLOCKALL, "lock_open", 32);

	manager->RemoveIcon(ID_TOOLS_GC);
	SetIcon(manager, ID_TOOLS_GC, "recycle", 16);
	SetIcon(manager, ID_TOOLS_GC, "recycle", 32);

	manager->RemoveIcon(ID_TOOLS_EXECUTESCRIPT);
	SetIcon(manager, ID_TOOLS_EXECUTESCRIPT, "script_go", 16);
	SetIcon(manager, ID_TOOLS_EXECUTESCRIPT, "script_go", 32);

	manager->RemoveIcon(ID_VIEW_REPORT);
	SetIcon(manager, ID_VIEW_REPORT, "report", 16);
	SetIcon(manager, ID_VIEW_REPORT, "report", 32);

	manager->RemoveIcon(ID_VIEW_PROPERTIES);
	SetIcon(manager, ID_VIEW_PROPERTIES, "table", 16);
	SetIcon(manager, ID_VIEW_PROPERTIES, "table", 32);

	manager->RemoveIcon(ID_SCRIPT_LINENUMBERS);
	SetIcon(manager, ID_SCRIPT_LINENUMBERS, "text_list_numbers", 16);
	SetIcon(manager, ID_SCRIPT_LINENUMBERS, "text_list_numbers", 32);

	manager->RemoveIcon(ID_VIEW_STARTPAGE);
	SetIcon(manager, ID_VIEW_STARTPAGE, "world", 16);
	SetIcon(manager, ID_VIEW_STARTPAGE, "world", 32);

	manager->RemoveIcon(ID_TOOLS_REPORTCRASHES);
	SetIcon(manager, ID_TOOLS_REPORTCRASHES, "bug_error", 16);
	SetIcon(manager, ID_TOOLS_REPORTCRASHES, "bug_error", 32);

	manager->RemoveIcon(ID_TOOLS_REPORTABUSE);
	SetIcon(manager, ID_TOOLS_REPORTABUSE, "shield", 16);
	SetIcon(manager, ID_TOOLS_REPORTABUSE, "shield", 32);

	manager->RemoveIcon(ID_FORMAT_UNGROUP);
	SetIcon(manager, ID_FORMAT_UNGROUP, "ungroup", 16);
	SetIcon(manager, ID_FORMAT_UNGROUP, "ungroup", 32);

	manager->RemoveIcon(ID_FORMAT_GROUP);
	SetIcon(manager, ID_FORMAT_GROUP, "group", 16);
	SetIcon(manager, ID_FORMAT_GROUP, "group", 32);
}

namespace RBX
{
	template <>
	template <>
	inline boost::shared_ptr<Hat> __cdecl Creatable<Instance>::create<Hat>()
	{
		return boost::shared_ptr<Hat>(new Hat(), Creatable<Instance>::Deleter());
	}
}

boost::shared_ptr<RBX::DataModel> getActiveDataModel() throw();

// Sets the fill color from the toolbar color selector.
void CMainFrame::OnColorSelector(NMHDR* notification, LRESULT* result)
{
	CRobloxControlColorSelector* control =
	    static_cast<CRobloxControlColorSelector*>(reinterpret_cast<NMXTPCONTROL*>(notification)->pControl);
	G3D::Color3uint8 color;
	color.r = GetRValue(control->GetColor());
	color.g = GetGValue(control->GetColor());
	color.b = GetBValue(control->GetColor());
	RBX::FillTool::color.set(RBX::BrickColor::closest(color));
	if (getActiveDataModel())
	{
		RBX::DataModel::Lock lock(getActiveDataModel());
		RBX::Verb* verb = getActiveDataModel()->getVerb("FillTool");
		verb->doIt(getActiveDataModel().get());
	}
	*result = TRUE;
}

