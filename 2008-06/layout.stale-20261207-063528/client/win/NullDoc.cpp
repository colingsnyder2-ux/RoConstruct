#include "CBrowserFrameWnd.h"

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
    if (menu && ::IsMenu(menu->m_hMenu)) {
        menu->DestroyMenu();
        SetMenu(NULL);
    }
    CWnd* pane = GetDescendantWindow(m_hWnd, AFX_IDW_PANE_FIRST, TRUE);
    pane->ModifyStyle(WS_BORDER, 0, SWP_FRAMECHANGED);
    pane->ModifyStyleEx(WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED);
    return 0;
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class CXTPFrameWndBase<CFrameWnd>;

#include "CBrowserDoc.h"

inline CNullDoc::CNullDoc()
{
}

CBrowserDoc::CBrowserDoc() : view(NULL) {}

IMPLEMENT_DYNCREATE(CNullDoc, CDocument)

// AFX_MSGMAP 0081242c (base CDocument 006a10be): entries 00812438, all -> OnUpdateDisabledCommand 004332f0.
BEGIN_MESSAGE_MAP(CNullDoc, CDocument)
    ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdateDisabledCommand)
    ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdateDisabledCommand)
    ON_UPDATE_COMMAND_UI(0x80b6, OnUpdateDisabledCommand)
END_MESSAGE_MAP()

// 00416690 (ICF): CNullDoc/CBrowserDoc vtable slot 24.
BOOL CNullDoc::IsModified()
{
    return FALSE;
}

// 007286a0 (ICF): CNullDoc/CBrowserDoc vtable slot 38; a null document never asks to save.
BOOL CNullDoc::SaveModified()
{
    return TRUE;
}

// 004332f0
void CNullDoc::OnUpdateDisabledCommand(CCmdUI* command)
{
    command->Enable(FALSE);
}
IMPLEMENT_DYNCREATE(CBrowserDoc, CNullDoc)
