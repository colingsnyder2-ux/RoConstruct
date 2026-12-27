// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CBrowserFrameWnd.h"
#include "CBrowserDoc.h"

IMPLEMENT_DYNCREATE(CBrowserFrameWnd, CXTPFrameWnd)

BEGIN_MESSAGE_MAP(CBrowserFrameWnd, CFrameWnd)
ON_WM_DESTROY()
ON_WM_CREATE()
ON_WM_NCDESTROY()
END_MESSAGE_MAP()

// 00433130: drop the frame's menu and give the pane a clean (borderless, no client edge) look.
int CBrowserFrameWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	CMenu* menu = GetMenu();
	if (menu && ::IsMenu(menu->m_hMenu))
	{
		menu->DestroyMenu();
		SetMenu(NULL);
	}
	CWnd* pane = GetDescendantWindow(m_hWnd, AFX_IDW_PANE_FIRST, TRUE);
	pane->ModifyStyle(WS_BORDER, 0, SWP_FRAMECHANGED);
	pane->ModifyStyleEx(WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED);
	return 0;
}

inline CNullDoc::CNullDoc() {}

IMPLEMENT_DYNCREATE(CNullDoc, CDocument)
// CBrowserDoc (CRuntimeClass 0080cfac, CreateObject 0040e4f0) is defined in BrowserView.cpp.

void CNullDoc::OnUpdateDisabledCommand(CCmdUI* command)
{
	command->Enable(FALSE);
}

BOOL CNullDoc::IsModified()
{
	return FALSE;
}

BOOL CNullDoc::SaveModified()
{
	return TRUE;
}

BEGIN_MESSAGE_MAP(CNullDoc, CDocument)
ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdateDisabledCommand)
ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdateDisabledCommand)
ON_UPDATE_COMMAND_UI(32950, OnUpdateDisabledCommand)
END_MESSAGE_MAP()
