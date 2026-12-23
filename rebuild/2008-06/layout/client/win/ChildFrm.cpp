// =============================================================================
// ChildFrm.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/ChildFrm.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CChildFrame.h"
#include "CMainFrame.h"
#include "CRenderSettings.h"

IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWnd)

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWnd)
    ON_WM_CREATE()
END_MESSAGE_MAP()

CChildFrame::~CChildFrame()
{
}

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

void CRbxChildFrame::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
    Default();
    CMainFrame* frame = static_cast<CMainFrame*>(GetParentFrame());
    if (frame && frame->stateF8 && frame->GetCommandBars()->GetCount() == 0) {
        lpMMI->ptMaxSize.x += 40;
        lpMMI->ptMaxSize.y += 40;
        lpMMI->ptMaxTrackSize.x += 40;
        lpMMI->ptMaxTrackSize.y += 40;
    }
    if (!IsZoomed()) {
        G3D::Vector2int16 size = CRenderSettings::singleton().getFullscreenSize();
        RECT rect = {0, 0, size.x, size.y};
        CalcWindowRect(&rect, 0);
        lpMMI->ptMaxTrackSize.x = rect.right - rect.left;
        lpMMI->ptMaxTrackSize.y = rect.bottom - rect.top;
    }
}
