// =============================================================================
// CChatPrompt.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CChatPrompt.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-browser /I{headers}/std-noinline-string
#include "CChatPrompt.h"
#include <XTToolkitPro.h>
#include "Network/Players.h"
#include "v8datamodel/DataModel.h"
#include <exception>

const char* chatPromptText = "To chat click here or press the \"/\" key";

BEGIN_MESSAGE_MAP(CChatPrompt, CEditView)
    ON_CONTROL_REFLECT(EN_CHANGE, OnChange)
    ON_WM_CHAR()
    ON_WM_SYSCHAR()
    ON_MESSAGE(WM_USER + 0x68, OnFocusMessage)
    ON_CONTROL_REFLECT(EN_SETFOCUS, OnSetFocusReflect)
    ON_WM_CREATE()
    ON_WM_CTLCOLOR_REFLECT()
END_MESSAGE_MAP()

BOOL CChatPrompt::PreCreateWindow(CREATESTRUCT& cs)
{
    if (!CEditView::PreCreateWindow(cs))
        return FALSE;
    cs.style &= ~(WS_VSCROLL | WS_HSCROLL | ES_AUTOHSCROLL);
    cs.style |= WS_DISABLED;
    return TRUE;
}

void CChatPrompt::OnChange() {}

void CChatPrompt::OnSetFocusReflect()
{
    CString text;
    GetWindowText(text);
    if (text.Compare(chatPromptText) == 0)
        SetWindowText("");
}

// 00411640 (118 B): CChatPrompt::OnCreate (message-map ON_WM_CREATE entry). The binary reads the XTP paint
// manager's bold font: XTPPaintManager() then &m_fontRegularBold (+0xf8), CFont::GetSafeHandle (+4), WM_SETFONT.
int CChatPrompt::OnCreate(LPCREATESTRUCT cs)
{
    brush.Attach(CreateSolidBrush(0x404040));
    if (CEditView::OnCreate(cs) == -1)
        return -1;
    SetFont(XTPPaintManager()->GetRegularBoldFont());
    SetWindowText(chatPromptText);
    return 0;
}

void CChatPrompt::OnSysChar(UINT, UINT, UINT)
{
    Default();
}

void CChatPrompt::OnChar(UINT ch, UINT, UINT)
{
    if (ch != VK_RETURN) {
        if (ch != VK_ESCAPE) {
            Default();
            return;
        }
        SetWindowText(chatPromptText);
        hostWindow->SetFocus();
        return;
    }
    CString text;
    GetWindowText(text);
    if (players && !text.IsEmpty()) {
        try {
            {
                RBX::DataModel::Lock lock(context);
                players->chat(std::string(static_cast<const char*>(text)));
            }
            SetWindowText(chatPromptText);
        } catch (const std::exception&) {
        }
    }
    hostWindow->SetFocus();
}

LRESULT CChatPrompt::OnFocusMessage(WPARAM, LPARAM)
{
    SetFocus();
    return 0;
}

HBRUSH CChatPrompt::CtlColor(CDC* dc, UINT)
{
    if (GetFocus() == this) {
        dc->SetTextColor(0);
        dc->SetBkColor(0x00fae6e6);
    } else {
        dc->SetTextColor(0x00c8ffff);
        dc->SetBkColor(0x00404040);
    }
    return brush;
}

