// ChildFrm.cpp
// MDI child window that stays maximised and without window controls.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
