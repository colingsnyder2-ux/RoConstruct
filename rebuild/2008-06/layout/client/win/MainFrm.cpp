// MainFrm.cpp
// Main application window: toolbars, docking panes, fullscreen, game layout and status bar.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "RobloxResource.h"
#include "util/scopedassign.h"

#include "CRenderSettings.h"
#include "v8datamodel/ToolsPart.h"
#include "util/FileSystem.h"
#include <GLG3D/Texture.h>
#include <GLG3D/VARArea.h>
#include "CPatchedControlComboBox.h"
#include "CRobloxControlColorSelector.h"
#include "CWrapperView.h"
#include "COutputView.h"
#include "CWebToolbox.h"
#include "LoginRenewer.h"
#include "MyXTPCommandBars.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Accoutrement.h"
#include "DHTMLWindow.h"
#include "CRobloxApp.h"
#include "CRobloxReportSubViews.h"
#include "RBXImage.h"
#include <G3D/GImage.h>
#include "v8tree/Verb.h"
#include "v8datamodel/HistoryRecord.h"
#include "v8tree/ServiceFind.h"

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

// mfc-noinline-pcxstr: CSimpleStringT::operator PCXSTR is called out of line (mfc90).
#include "RobloxCrashReporter.h"
#include "VersionInfo.h"
#include "util/standardout.h"
#include <direct.h>
#include <afxdisp.h>
#include <atlcom.h>
#include <G3D/Log.h>
#include "util/Guid.h"
#include <G3D/debugAssert.h>
#include <boost/thread/tss.hpp>
#include "LogReports.h"

bool silentCrashReport;

// Set by MainLogManager construction and cleared during its destruction.
MainLogManager* mainLogManager = 0;

CString __stdcall logDirectory()
{
	std::string directory = RBX::FileSystem::getUserAppDataDirectory(true, "logs");
	return directory.c_str();
}

inline CrashReporter::CrashReporter()
{
	singleton = this;
}

// Configures crash dump settings, including the dump path, app name and version.
RobloxCrashReporter::RobloxCrashReporter(const char* pathToMinidump, const char* appName, MINIDUMP_TYPE minidumpType)
{
	controls.minidumpType = minidumpType;
	controls.actionToTake = 0xc;
	strcpy(controls.pathToMinidump, pathToMinidump);
	strcpy(controls.appName, appName);
	CVersionInfo info;
	info.Load(ATL::_AtlBaseModule.GetModuleInstance());
	CString version = info.GetFileVersionAsString();
	strcpy(controls.appVersion, version);
}

// Writes the crash dump, then shows one apology message unless running silently.
LONG RobloxCrashReporter::ProcessException(EXCEPTION_POINTERS* ExceptionInfo)
{
	LONG result = CrashReporter::ProcessException(ExceptionInfo);
	static bool messageShown = silentCrashReport;
	if (!messageShown)
	{
		messageShown = true;
		MessageBoxA(
		    NULL, "An unexpected error occurred and ROBLOX needs to quit.  We're sorry!", "ROBLOX Crash", MB_OK);
	}
	return result;
}

std::string MoveRelative(const char* fileName, std::string folder);

// Closes the thread's log and moves it to the error or archive folder.
LogManager::~LogManager()
{
	if (log)
	{
		std::string path(log->logFile);
		RBX::Log::Severity severity = log->worstSeverity;
		delete log;
		log = 0;
		if (severity == RBX::Log::Error)
			MoveRelative(path.c_str(), "error\\");
		else
			MoveRelative(path.c_str(), "archive\\");
	}
}

extern bool loggingEnabled;

// Returns the log, creating it on first use if logging is enabled.
RBX::Log* LogManager::getLog()
{
	if (!loggingEnabled)
		return 0;
	if (!log)
		log = new RBX::Log(getLogPath().c_str(), name.c_str());
	return log;
}

MainLogManager* LogManager::getMainLogManger()
{
	return mainLogManager;
}

ATL::CPath LogManager::GetLogPath() const
{
	std::string result = RBX::FileSystem::getUserAppDataDirectory(true, "logs");
	return result.c_str();
}

// True if any crash dump files are waiting in the log folder.
bool MainLogManager::hasCrashLogs() const
{
	ATL::CPath path = GetLogPath();
	path.AddBackslash();

	WIN32_FIND_DATA FindFileData;
	HANDLE hFind = FindFirstFile(path + "*.dmp", &FindFileData);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
			{
				return true;
			}
		} while (FindNextFile(hFind, &FindFileData));
	}

	return false;
}

// Moves a file into a subfolder next to it, creating the folder.
std::string MoveRelative(const char* fileName, std::string folder)
{
	ATL::CPath dir(fileName);
	dir.RemoveFileSpec();
	dir.Append(folder.c_str());
	if (!dir.FileExists())
		_mkdir(dir);
	ATL::CPath file(fileName);
	file.StripPath();
	dir.Append(file);
	if (!MoveFile(fileName, dir))
		DeleteFile(fileName);
	return std::string(dir);
}

// Moves crash dumps into the archive and returns their new paths.
std::vector<std::string> MainLogManager::archiveCrashLogs()
{
	std::vector<std::string> result;

	ATL::CPath path = GetLogPath();
	path.AddBackslash();

	WIN32_FIND_DATA FindFileData;
	HANDLE hFind = FindFirstFile(path + "*.dmp", &FindFileData);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
			{
				result.push_back(MoveRelative(path + FindFileData.cFileName, "archive\\"));

				std::string wildCard = FindFileData.cFileName;
				wildCard = wildCard.substr(0, 9) + "*.*";

				WIN32_FIND_DATA FindOtherFileData;
				HANDLE hFindOther = FindFirstFile(path + wildCard.c_str(), &FindOtherFileData);
				if (hFindOther != INVALID_HANDLE_VALUE)
				{
					do
					{
						if (!(FindOtherFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
						{
							result.push_back(MoveRelative(path + FindOtherFileData.cFileName, "archive\\"));
						}
					} while (FindNextFile(hFindOther, &FindOtherFileData));
				}
			}
		} while (FindNextFile(hFind, &FindFileData));
	}

	return result;
}

// Builds a log file path from the session id and a suffix.
std::string MainLogManager::MakeLogFileName(const char* suffix)
{
	ATL::CPath path = GetLogPath();

	std::string fileName = "log_";
	fileName += logIdentity;

	fileName.erase(12);
	fileName.erase(4, 3);
	fileName += suffix;
	fileName += ".txt";

	path.Append(fileName.c_str());

	return (LPCSTR)path;
}

// Prints an event to standard out with a severity matching its type.
void LogManager::ReportEvent(WORD type, const char* message)
{
	switch (type)
	{
	case EVENTLOG_SUCCESS:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
		break;
	case EVENTLOG_ERROR_TYPE:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "%s", message);
		break;
	case EVENTLOG_INFORMATION_TYPE:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
		break;
	case EVENTLOG_AUDIT_SUCCESS:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
		break;
	case EVENTLOG_AUDIT_FAILURE:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "%s", message);
		break;
	}
}

// Logs a failed assertion and optionally asks the user what to do.
bool MainLogManager::handleDebugAssert(const char* expression, const std::string& message, const char* filename,
    int lineNumber, bool& ignoreAlways, bool useGuiPrompt)
{
	CString eventMessage;
	if (message.length() > 0)
	{
		eventMessage.Format(
		    "Assertion failed: %s\n\nMessage: %s\n\n%s(%d)", expression, message.c_str(), filename, lineNumber);
	}
	else
	{
		eventMessage.Format("Assertion failed: %s\n%s(%d)", expression, filename, lineNumber);
	}
	ReportEvent(EVENTLOG_WARNING_TYPE, eventMessage);

	return false;
}

// Formats a G3D assertion failure into a message and reports it.
bool MainLogManager::handleG3DFailure(const char* expression, const std::string& message, const char* filename,
    int lineNumber, bool& ignoreAlways, bool useGuiPrompt)
{
	CString eventMessage;
	if (message.length() > 0)
	{
		eventMessage.Format(
		    "G3D Error: %s\n\nMessage: %s\n\n%s(%d)", expression, message.c_str(), filename, lineNumber);
	}
	else
	{
		eventMessage.Format("G3D Error: %s\n%s(%d)", expression, filename, lineNumber);
	}
	ReportEvent(EVENTLOG_ERROR_TYPE, eventMessage);

	// Crash on purpose so the crash reporter writes a dump.
	int* p = NULL;
	*p = p[1];

	return false;
}

const char* currentThreadName();

LogManager::LogManager(const char* label) : log(0), threadId(GetCurrentThreadId()), name(label) {}

ThreadLogManager::ThreadLogManager() : LogManager(currentThreadName()) {}

namespace
{
	boost::thread_specific_ptr<ThreadLogManager>* threadLogs;
	boost::once_flag threadLogsOnce = BOOST_ONCE_INIT;

	void initializeThreadLogs()
	{
		static boost::thread_specific_ptr<ThreadLogManager> storage;
		threadLogs = &storage;
	}
}

// Returns the calling thread's log manager, creating it on first use.
ThreadLogManager* currentThreadLogManager()
{
	boost::call_once(initializeThreadLogs, threadLogsOnce);
	ThreadLogManager* manager = threadLogs->get();
	if (!manager)
	{
		manager = new ThreadLogManager;
		threadLogs->reset(manager);
	}
	return manager;
}

// Formats an HRESULT with file and line and sends it to the status log.
void __cdecl reportWorkspaceHResult(int severity, HRESULT code, const char* file, int line)
{
	COleException error;
	char buffer[1024];
	error.m_sc = code;
	error.COleException::GetErrorMessage(buffer, 1024, 0);
	CStringA message;
	message.Format("HRESULT = %d: %s\n%s(%d)", code, buffer, file, line);
	LogManager::ReportEvent(static_cast<WORD>(severity), message);
}

// Returns this session's main log file path.
std::string MainLogManager::getLogPath()
{
	CString directory = logDirectory();
	std::string filename("log_");
	filename += logIdentity;
	filename.erase(12, std::string::npos);
	filename.erase(4, 3);
	filename += ".txt";
	const char* text = filename.c_str();
	char* buffer = directory.GetBuffer(CString::StringLength(text) + directory.GetLength() + 1);
	PathAppendA(buffer, text);
	directory.ReleaseBuffer();
	return std::string(static_cast<const char*>(directory));
}

// Returns the main log or the current thread's own log.
RBX::Log* MainLogManager::provideLog()
{
	if (GetCurrentThreadId() == threadId)
		return LogManager::getLog();
	return currentThreadLogManager()->getLog();
}

// Reports a pure virtual call and then crashes deliberately.
void __cdecl purecallHandler()
{
	CString eventMessage;
	eventMessage.Format("Pure Call Error");
	LogManager::ReportEvent(EVENTLOG_ERROR_TYPE, eventMessage);

	int* p = NULL;
	*p = p[1];
}

// Adds the thread name and id to the main log file name.
std::string ThreadLogManager::getLogPath()
{
	std::string result = mainLogManager->getLogPath();
	CString suffix;
	suffix.Format("_%s_%d", name.c_str(), threadId);
	result.insert(result.size() - 4, static_cast<const char*>(suffix));
	return result;
}

void LogManager::ReportException(const std::exception& error)
{
	RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, error.what());
}

// Reports an HRESULT with its message, file and line.
void LogManager::ReportEvent(WORD type, HRESULT hr, const char* file, int line)
{
	COleException exception;
	exception.m_sc = hr;
	char message[1024];
	exception.GetErrorMessage(message, 1024);

	CString text;
	text.Format("HRESULT = %d: %s\n%s(%d)", hr, message, file, line);
	ReportEvent(type, text);
}

HRESULT LogManager::ReportCOMError(const GUID& guid, const char* message, HRESULT hr)
{
	ReportEvent(EVENTLOG_ERROR_TYPE, message);
	return AtlReportError(guid, message, GUID_NULL, hr);
}

HRESULT LogManager::ReportExceptionAsCOMError(const GUID& guid, const std::exception& e)
{
	return ReportCOMError(guid, e.what(), S_OK);
}

bool loggingEnabled = true;

// Moves the G3D log to the error or archive folder at shutdown.
MainLogManager::~MainLogManager()
{
	if (G3D::Log::common())
	{
		std::string path = G3D::Log::getCommonLogFilename();
		delete G3D::Log::common();
		if (RBX::Log::aggregateWorstSeverity == RBX::Log::Error)
			MoveRelative(path.c_str(), "error\\");
		else
			MoveRelative(path.c_str(), "archive\\");
	}
	::mainLogManager = 0;
}

// Assigns a session id, trims old logs and starts the G3D log.
MainLogManager::MainLogManager(const char* productName) : LogManager(productName)
{
	RBX::Guid::generateGUID(logIdentity);
	CullLogs("\\", 32);
	CullLogs("error\\", 32);
	CullLogs("archive\\", 32);

	std::string path = getLogPath();
	path.erase(path.size() - 4);
	path += "_G3D.txt";
	new G3D::Log(path);

	::mainLogManager = this;
	RBX::Log::setLogProvider(this);
	G3D::setAssertionHook(handleDebugAssert);
	G3D::setFailureHook(handleG3DFailure);
	_set_purecall_handler(purecallHandler);
}

// Starts the crash dump reporter.
void MainLogManager::startCrashReporter()
{
	std::string appName("log_");
	appName += logIdentity;
	appName.erase(12, std::string::npos);
	appName.erase(4, 3);
	crashReporter.reset(new RobloxCrashReporter(GetLogPath(), appName.c_str(), MiniDumpWithDataSegs));
	crashReporter->Start();
}

namespace
{
	// Finds the first file created after the given one.
	struct DateCompare
	{
		ATL::CFileTime fileTime;

		DateCompare(const WIN32_FIND_DATA& data) : fileTime(data.ftCreationTime) {}

		bool operator()(WIN32_FIND_DATA data) const { return fileTime < ATL::CFileTime(data.ftCreationTime); }
	};
}

// Deletes the oldest files in a log folder beyond a maximum count.
void MainLogManager::CullLogs(const char* folder, int maxLogs)
{
	ATL::CPath path = GetLogPath();
	path.Append(folder);
	path.AddBackslash();

	std::list<WIN32_FIND_DATA> files;

	WIN32_FIND_DATA FindFileData;
	HANDLE hFind = FindFirstFile(path + "*.*", &FindFileData);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
			{
				files.insert(std::find_if(files.begin(), files.end(), DateCompare(FindFileData)), FindFileData);
			}
		} while (FindNextFile(hFind, &FindFileData));
	}

	std::list<WIN32_FIND_DATA>::iterator iter = files.begin();
	for (size_t i = maxLogs; i < files.size(); ++i)
	{
		DeleteFile(path + iter->cFileName);
		++iter;
	}
}
