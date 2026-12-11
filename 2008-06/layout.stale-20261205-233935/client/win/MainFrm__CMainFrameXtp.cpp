// =============================================================================
// MainFrm__CMainFrameXtp.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/MainFrm__CMainFrameXtp.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CMainFrame.h"
#include "CPatchedControlComboBox.h"
#include "CRobloxControlColorSelector.h"
#include "CWrapperView.h"
#include "COutputView.h"
#include "CRobloxReportView.h"
#include "CWebToolbox.h"
#include "CDataModelPropGrid.h"

// Report pane view (docking pane 0x8c): only its runtime class is used here.
class CRobloxReportPaneView : public CRobloxReportView { DECLARE_DYNCREATE(CRobloxReportPaneView) };

IMPLEMENT_DYNCREATE(CWrapperView, CView)

CWrapperView::CWrapperView()
{
}

void CWrapperView::OnDraw(CDC*)
{
}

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
    switch (message) {
    case WM_CREATE: {
        CRect rect(0, 0, 100, 100);
        if (!tree.Create(WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN, rect, this, 0)) {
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

LRESULT CMainFrame::handle_4314e0(WPARAM wParam, LPARAM lParam)
{
    if (wParam == XTP_DPN_SHOWWINDOW) {
        CXTPDockingPane* pane = (CXTPDockingPane*)lParam;
        if (!pane->IsValid()) {
            switch (pane->GetID()) {
            case 0xc1:
                if (!splitter || !splitter->m_hWnd) {
                    splitter.reset(new CXTSplitterWnd);
                    if (!splitter->CreateStatic(this, 2, 1, WS_CHILD | WS_VISIBLE, AFX_IDW_PANE_FIRST))
                        return FALSE;
                    selectionCaption.reset(new CSelectionCaption);
                    if (!static_cast<CXTCaption*>(selectionCaption.get())->Create(splitter.get(), _T(""), 2, 0x10000201,
                                                  CRect(0, 0, 0, 0), splitter->IdFromRowCol(0, 0)))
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
            case 0xc2: {
                CWnd* view = pane->AttachView(this, RUNTIME_CLASS(CWrapperView));
                if (view && ::IsWindow(view->m_hWnd)) view->SendMessage(WM_INITIALUPDATE);
                return TRUE;
            }
            case 0xc0: {
                CWnd* view = pane->AttachView(this, RUNTIME_CLASS(CStandardOutputView));
                if (view && ::IsWindow(view->m_hWnd)) view->SendMessage(WM_INITIALUPDATE);
                return TRUE;
            }
            case 0x8c: {
                CWnd* view = pane->AttachView(this, RUNTIME_CLASS(CRobloxReportPaneView));
                if (view && ::IsWindow(view->m_hWnd)) view->SendMessage(WM_INITIALUPDATE);
                return TRUE;
            }
            case 0xbf: {
                CWnd* view = pane->AttachView(this, RUNTIME_CLASS(CWebToolbox));
                if (view && ::IsWindow(view->m_hWnd)) view->SendMessage(WM_INITIALUPDATE);
                return TRUE;
            }
            }
        } else
            return TRUE;
    }
    return FALSE;
}

int CMainFrame::handle_42fcf0(void* p)
{
    LPCREATEBARSTRUCT lpCreatePopup = (LPCREATEBARSTRUCT)p;
    if (lpCreatePopup->bPopup && _tcscmp(lpCreatePopup->lpcstrCaption, _T("Camera Positioning")) == 0) {
        CXTPPopupBar* popup = CXTPPopupBar::CreatePopupBar(GetCommandBars());
        popup->SetTearOffPopup(lpCreatePopup->lpcstrCaption, 1001, 400);
        lpCreatePopup->pCommandBar = popup;
        return TRUE;
    }
    return FALSE;
}

int CMainFrame::handle_42fe00(void* p)
{
    LPCREATECONTROLSTRUCT lpCreateControl = (LPCREATECONTROLSTRUCT)p;
    if (lpCreateControl->bToolBar) {
        CXTPToolBar* toolBar = DYNAMIC_DOWNCAST(CXTPToolBar, lpCreateControl->pCommandBar);
        if (!toolBar)
            return FALSE;
        if (lpCreateControl->nID == 0xe12b) {
            lpCreateControl->controlType = xtpControlSplitButtonPopup;
            return TRUE;
        }
        if (lpCreateControl->nID == 0xe12c) {
            lpCreateControl->controlType = xtpControlSplitButtonPopup;
            return TRUE;
        }
        if (lpCreateControl->nID == 0x80db) {
            lpCreateControl->pControl = (CXTPControl*)CXTPControlButton::CreateObject();
            lpCreateControl->pControl->SetFlags(lpCreateControl->pControl->GetFlags() & ~xtpFlagManualUpdate);
            lpCreateControl->pControl->SetStyle(xtpButtonCaption);
            return TRUE;
        }
        if (lpCreateControl->nID == 0x80f6) {
            lpCreateControl->pControl = (CXTPControl*)CXTPControlButton::CreateObject();
            lpCreateControl->pControl->SetFlags(lpCreateControl->pControl->GetFlags() & ~xtpFlagManualUpdate);
            lpCreateControl->pControl->SetStyle(xtpButtonCaption);
            return TRUE;
        }
        if (lpCreateControl->nID == 0x80c3) {
            CXTPControlComboBox* combo = new CPatchedControlComboBox();
            combo->SetDropDownListStyle(TRUE);
            combo->SetCaption(_T("Command >"));
            combo->SetStyle(xtpButtonCaption);
            combo->SetFlags(xtpFlagControlStretched);
            lpCreateControl->pControl = combo;
            return TRUE;
        }
        if (lpCreateControl->nID == 0x8040) {
            CXTPControlPopupColor* popupColor = (CXTPControlPopupColor*)CXTPControlPopupColor::CreateObject();
            CXTPPopupBar* colorBar = CXTPPopupToolBar::CreatePopupToolBar(GetCommandBars());
            popupColor->SetCommandBar(colorBar);
            colorBar->GetControls()->Add(new CRobloxControlColorSelector(), 0x8d);
            colorBar->SetTearOffPopup(_T("Color"), 0x3ed, FALSE);
            colorBar->EnableCustomization(TRUE);
            colorBar->InternalRelease();
            lpCreateControl->pControl = popupColor;
            return TRUE;
        }
    }
    return FALSE;
}

void CMainFrame::handle_42fbf0()
{
    CXTPCommandBars* commandBars = GetCommandBars();
    if (commandBars) {
        CXTPCustomizeSheet sheet(commandBars);
        CXTPCustomizeOptionsPage options(&sheet);
        sheet.AddPage(&options);
        CXTPCustomizeCommandsPage* commands = sheet.GetCommandsPage();
        commands->AddCategories(0x81);           // IDR_MAINFRAME
        commands->InsertAllCommandsCategory();
        commands->InsertBuiltInMenus(0x81);
        commands->InsertNewMenuCategory();
        sheet.DoModal();
    }
}
