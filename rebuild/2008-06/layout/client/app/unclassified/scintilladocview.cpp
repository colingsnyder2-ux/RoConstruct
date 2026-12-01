// =============================================================================
// AutoRecover_00462040.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00462040.cpp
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

extern "C" char g_0081a8c8[];   // INFERRED: unnamed global at 0x0081a8c8 in the original
#include "stdafx.h"

// INFERRED: CScriptEditor.h includes Platform.h, which is not on the fixed include path.
// To avoid that header, the member is defined as an extern "C" function with a
// local CView-derived helper, using the fn_<address> convention.

// INFERRED: 0x932fb0 is _scintillaEditState.pFindReplaceDlg; only its CWnd base is used here.
extern "C" CWnd* g_00932fb0;

// INFERRED: CRuntimeClass of CScintillaView at ((int)&g_0081a8c8)
#define Local_00462040_RTC ((CRuntimeClass*)((int)&g_0081a8c8))

struct Local_00462040 : public CView
{
    void DoDestroy();
};

void Local_00462040::DoDestroy()
{
    if (g_00932fb0)
    {
        CWinApp* pApp = AfxGetApp();
        int nScintillaViews = 0;

        if (pApp->m_pDocManager)
        {
            POSITION pos = pApp->m_pDocManager->GetFirstDocTemplatePosition();
            while (pos && (nScintillaViews == 0))
            {
                CDocTemplate* pTemplate = pApp->m_pDocManager->GetNextDocTemplate(pos);
                POSITION pos2 = pTemplate->GetFirstDocPosition();
                while (pos2 && (nScintillaViews == 0))
                {
                    CDocument* pDoc = pTemplate->GetNextDoc(pos2);
                    POSITION pos3 = pDoc->GetFirstViewPosition();
                    while (pos3 && (nScintillaViews == 0))
                    {
                        CView* pView = pDoc->GetNextView(pos3);
                        if (pView->IsKindOf(Local_00462040_RTC) && (pView != this) && ::IsWindow(pView->GetSafeHwnd()))
                            ++nScintillaViews;
                    }
                }
            }
        }

        if (nScintillaViews == 0)
        {
            if (::IsWindow(g_00932fb0->m_hWnd))
                g_00932fb0->SendMessage(WM_CLOSE);
            g_00932fb0 = NULL;
        }
    }

    CWnd::OnDestroy();
}

extern "C" void __fastcall fn_00462040(CView* self, int unusedEdx)
{
    static_cast<Local_00462040*>(self)->DoDestroy();
}
