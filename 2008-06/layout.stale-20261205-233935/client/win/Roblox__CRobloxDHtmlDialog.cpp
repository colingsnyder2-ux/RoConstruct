// =============================================================================
// Roblox__CRobloxDHtmlDialog.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/Roblox__CRobloxDHtmlDialog.cpp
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

#include "CRobloxDHtmlDialog.h"
#include "util/Http.h"
#include <exdispid.h>
IMPLEMENT_DYNAMIC(CRobloxDHtmlDialog, CDHtmlDialog)

BEGIN_EVENTSINK_MAP(CRobloxDHtmlDialog, CDHtmlDialog)
    ON_EVENT(CRobloxDHtmlDialog, 102, DISPID_BEFORENAVIGATE2, BeforeNavigate2,
        VTS_DISPATCH VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PBOOL)
    ON_EVENT(CRobloxDHtmlDialog, 102, DISPID_WINDOWCLOSING, WindowClosing, VTS_BOOL VTS_PBOOL)
END_EVENTSINK_MAP()

__declspec(noinline) HRESULT __cdecl checkDialogUrl(const char* url)
{
    return RBX::Http::trustCheck(url) ? S_OK : E_FAIL;
}

CRobloxDHtmlDialog::CRobloxDHtmlDialog(UINT dialog, UINT html, CWnd* parent)
    : CDHtmlDialog(dialog, html, parent)
{
    m_bUseHtmlTitle = TRUE;
    SetHostFlags(m_dwHostFlags | 0x01844013);
}

CRobloxDHtmlDialog::CRobloxDHtmlDialog(UINT dialog, const char* location, CWnd* parent)
    : CDHtmlDialog(dialog, 0x72, parent), url(location)
{
    m_bUseHtmlTitle = TRUE;
    SetHostFlags(m_dwHostFlags | 0x01844013);
}

int CRobloxDHtmlDialog::OnInitDialog(void)
{
    CDHtmlDialog::OnInitDialog();
    if (url.length() != 0)
    {
        const char* (std::string::*pc)() const = &std::string::c_str;
        Navigate((url.*pc)(), 0, 0, 0, 0, 0);
        return 0;
    }
    return 1;
}

BOOL CRobloxDHtmlDialog::IsExternalDispatchSafe()
{
    return TRUE;
}

void CRobloxDHtmlDialog::BeforeNavigate2(LPDISPATCH browser, VARIANT* location,
    VARIANT*, VARIANT*, VARIANT*, VARIANT*, BOOL* cancel)
{
    extern long __cdecl checkDialogUrl(const char*);
    CString address(location->bstrVal);
    const char* (ATL::CSimpleStringT<char, 1>::*text)() const = &ATL::CSimpleStringT<char, 1>::operator const char*;
    if (checkDialogUrl((address.*text)()))
        *cancel = 1;
    else
        OnBeforeNavigate(browser, (address.*text)());
}

void CRobloxDHtmlDialog::WindowClosing(BOOL, BOOL* cancel)
{
    *cancel = -1;
    CString result;
    DDX_DHtml_ElementText("DialogResult", DISPID_A_VALUE, result, TRUE);
    const char* (ATL::CSimpleStringT<char, 1>::*text)() const = &ATL::CSimpleStringT<char, 1>::operator const char*;
    if (result.Compare("") != 0 && atoi((result.*text)()) == 1)
        OnOK();
    else
        OnCancel();
}
