// =============================================================================
// Roblox.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/Roblox.cpp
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

#include <stddef.h>
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "AppLeaves2008/IDEDocManager2008.h"

// Layout probes (mov eax, imm32; ret) read by tests/record_native_app_leaves2008_services.py.

// DHTMLWindowService: Creatable<Instance>::create<DHTMLWindowService> 0041cda0 mallocs 0x130; Service is the empty
// base at mdisp 0x130 (RTTI of vtable 0080efd4).
int nativeDHTMLWindowServiceSize() { return sizeof(DHTMLWindowService); }
int nativeDHTMLWindowServiceInstanceSize() { return sizeof(RBX::Instance); }
// CIDEDocManager: InitInstance news 0x30; the constructor 00449910 stores the templates at +0x24, +0x20, +0x28, +0x2c.
struct IDEDocManagerLayout : CIDEDocManager {
    static void check();
};
void IDEDocManagerLayout::check()
{
    typedef char Base[sizeof(CDocManager) == 0x20 ? 1 : -1];
    typedef char Browser[offsetof(IDEDocManagerLayout, browserTemplate) == 0x20 ? 1 : -1];
    typedef char Play[offsetof(IDEDocManagerLayout, playTemplate) == 0x24 ? 1 : -1];
    typedef char Script[offsetof(IDEDocManagerLayout, scriptTemplate) == 0x28 ? 1 : -1];
    typedef char Objects[offsetof(IDEDocManagerLayout, objectBrowserTemplate) == 0x2c ? 1 : -1];
}
int nativeIDEDocManagerSize() { return sizeof(CIDEDocManager); }

#include "CRobloxDHtmlDialog.h"
#include "util/Http.h"
#include <exdispid.h>

IMPLEMENT_DYNAMIC(CRobloxDHtmlDialog, CDHtmlDialog)

BEGIN_EVENTSINK_MAP(CRobloxDHtmlDialog, CDHtmlDialog)
    ON_EVENT(CRobloxDHtmlDialog, 102, DISPID_BEFORENAVIGATE2, BeforeNavigate2,
        VTS_DISPATCH VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PVARIANT VTS_PBOOL)
    ON_EVENT(CRobloxDHtmlDialog, 102, DISPID_WINDOWCLOSING, WindowClosing, VTS_BOOL VTS_PBOOL)
END_EVENTSINK_MAP()

// Original 0041dcb0; name inferred from its call to Http::trustCheck.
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

// Inactive native 2008-06 CIDEDocManager (native-headers/AppLeaves2008/IDEDocManager2008.h). The original
// bodies sit in the CRobloxApp unit (00449ae0, 0044a150, 0044abd0); the
// constructor 00449910 is in AppLeaves2008IDEDocManagerCtor.cpp (it needs the view/document class headers).
// CRobloxApp.cpp is not edited.
#include <afxpriv.h>
#include <stdexcept>

void reportDocumentException(const std::exception& error);   // 00428850 (DocumentException.cpp)

BOOL CIDEDocManager::DoPromptFileName(CString& fileName, UINT nIDSTitle, DWORD lFlags, BOOL bOpenFileDialog,
                                      CDocTemplate* pTemplate)
{
    if (pTemplate == NULL)
        pTemplate = playTemplate;
    return CDocManager::DoPromptFileName(fileName, nIDSTitle, lFlags, bOpenFileDialog, pTemplate);
}

void CIDEDocManager::OnFileNew()
{
    pendingPlayError.reset();
    CDocument* document = playTemplate->OpenDocumentFile(NULL, TRUE);
    try
    {
        throwPendingPlayError();
    }
    catch (std::exception& e)
    {
        reportDocumentException(e);
        AfxMessageBox(AFX_IDP_FAILED_TO_CREATE_DOC);
        if (document)
            document->OnCloseDocument();
    }
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::scoped_ptr<std::exception>;

// Inactive native 2008-06 CRbxDocTemplate / CRbxPlayDocTemplate (native-headers/AppLeaves2008/RbxDocTemplates2008.h).
// LogManager.h (donor, via CRobloxApp.h) builds ThreadLogManager's inline constructor from RBX::get_thread_name;
// declared here as in the sibling AppLeftovers.cpp unit.
namespace RBX { const char* get_thread_name(); }
#include "AppLeaves2008/RbxDocTemplates2008.h"
#include "CRobloxApp.h"

extern CRobloxApp theApp;   // 0096dbe0 (ecx of the 00449bf0 call in 0044a170)

#ifdef NATIVE_APPLEAVES2008_PENDING
// 0044a170: theApp.initializeFramework(true) (push 1; 00449bf0 tests its argument as a byte), then the
// CDocTemplate::CreateNewFrame import. The header blocker is gone (CRobloxApp.h:40 declares
// BOOL initializeFramework(bool) // 00449bf0) and with the guard defined this body is exact in this unit (batch 22
// isolated trial). It stays guarded only because native-classes/CRbxDocTemplate.cpp (native-headers/CRbxDocTemplate.h)
// already defines the same CRbxDocTemplate::CreateNewFrame, exact there: one class owner must be chosen first.
CFrameWnd* CRbxDocTemplate::CreateNewFrame(CDocument* pDoc, CFrameWnd* pOther)
{
    theApp.initializeFramework(true);
    return CMultiDocTemplate::CreateNewFrame(pDoc, pOther);
}
#endif

void CRbxPlayDocTemplate::RemoveDocument(CDocument* pDoc)
{
    CMultiDocTemplate::RemoveDocument(pDoc);
    if (pDoc == playDocument)
        playDocument = 0;
}

CDocument* CRbxPlayDocTemplate::openDocumentFile(LPCTSTR lpszPathName, BOOL bMakeVisible)
{
    lastError = "";
    CDocument* pDocument = CreateNewDocument();
    if (pDocument == NULL)
    {
        lastError = "CDocTemplate::CreateNewDocument returned NULL";
        AfxMessageBox(AFX_IDP_FAILED_TO_CREATE_DOC);
        return NULL;
    }

    BOOL bAutoDelete = pDocument->m_bAutoDelete;
    pDocument->m_bAutoDelete = FALSE;
    CFrameWnd* pFrame = CreateNewFrame(pDocument, NULL);
    pDocument->m_bAutoDelete = bAutoDelete;
    if (pFrame == NULL)
    {
        lastError = "CreateNewFrame returned NULL";
        AfxMessageBox(AFX_IDP_FAILED_TO_CREATE_DOC);
        delete pDocument;
        return NULL;
    }

    if (lpszPathName == NULL)
    {
        SetDefaultTitle(pDocument);
        if (!bMakeVisible)
            pDocument->m_bEmbedded = TRUE;
        if (!pDocument->OnNewDocument())
        {
            lastError = "CDocument::OnNewDocument returned FALSE";
            pFrame->DestroyWindow();
            return NULL;
        }
        m_nUntitledCount++;
    }
    else
    {
        CWaitCursor wait;
        if (!pDocument->OnOpenDocument(lpszPathName))
        {
            lastError = "CDocument::OnNewDocument returned FALSE (v2)";
            pFrame->DestroyWindow();
            return NULL;
        }
        pDocument->SetPathName(lpszPathName);
    }

    InitialUpdateFrame(pFrame, pDocument, bMakeVisible);
    return pDocument;
}

#include "CRobloxCommandLineInfo.h"
#include "util/standardout.h"
#include <stdlib.h>

extern CString applicationBaseUrlText;
void nativeCommandLineBaseUrl(CString value)
{
    applicationBaseUrlText = value;
}

void CRobloxCommandLineInfo::ParseParam(const char* parameter, BOOL flag, BOOL last)
{
    if (flag28) {
        nativeCommandLineBaseUrl(parameter);
        flag28 = false;
        ParseLast(last);
        return;
    }
    if (flag29) {
        { std::string value(parameter); files.push_back(value); }
        flag29 = false;
        ParseLast(last);
        return;
    }
    if (flag) {
        if (CString("No3D").CompareNoCase(parameter) == 0) {
            noStartPage = true; ParseLast(last); return;
        }
        if (CString("Browser").CompareNoCase(parameter) == 0) {
            embeddedIde = true; ParseLast(last); return;
        }
        if (CString("BaseUrl").CompareNoCase(parameter) == 0) {
            flag28 = true; ParseLast(last); return;
        }
        if (CString("Script").CompareNoCase(parameter) == 0) {
            flag29 = true; ParseLast(last); return;
        }
    }
    CCommandLineInfo::ParseParam(parameter, flag, last);
}

CRobloxCommandLineInfo::CRobloxCommandLineInfo()
    : flag28(false), flag29(false), flag2a(false), flag2b(false),
      flag2c(false), flag2d(false), embeddedIde(false), noStartPage(false)
{
    if (__argc > 0) {
        std::string command;
        for (int i = 0; i < __argc; ++i) {
            if (i) command += " ";
            command += __argv[i];
        }
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, command.c_str());
    }
}

void destroyCommandLineInfo(CRobloxCommandLineInfo* info)
{
    info->CRobloxCommandLineInfo::~CRobloxCommandLineInfo();
}

// 0044a950 ?openFileFailed@CRobloxApp@@QAEHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include <string>

int CRobloxApp::openFileFailed(std::basic_string<char,std::char_traits<char>,std::allocator<char> > value)
{
    return !openFile(value);
}

#include "CRobloxControlColorSelector.h"
#include "v8datamodel/BrickColor.h"
#include <G3D/Color3uint8.h>
#include <algorithm>

IMPLEMENT_XTP_CONTROL(CRobloxControlColorSelector, CXTPControl)

int CRobloxControlColorSelector::nextColorId;
std::vector<CRobloxControlColorSelector::CColorInfo> CRobloxControlColorSelector::colors;

// Inlined into addColor and SetColor: both copy the BrickColor argument into a local first.
static COLORREF toColorRef(RBX::BrickColor color)
{
    return RGB(color.color3uint8().r, color.color3uint8().g, color.color3uint8().b);
}

void CRobloxControlColorSelector::addColor(RBX::BrickColor color)
{
    CColorInfo info(toColorRef(color), nextColorId++);
    info.strTip = color.name().c_str();
    colors.push_back(info);
}

CRobloxControlColorSelector::CRobloxControlColorSelector()
    : m_bColorPicked(false)
{
    if (colors.empty())
        std::for_each(RBX::BrickColor::colorPalette().begin(), RBX::BrickColor::colorPalette().end(), &addColor);
    m_nSelected = -1;
    m_clr = (COLORREF)-1;
    SetFlags(xtpFlagNoMovable);
    m_nPressed = -1;
}

COLORREF CRobloxControlColorSelector::GetColor() const
{
    return m_clr;
}

void CRobloxControlColorSelector::SetColor(COLORREF clr)
{
    m_clr = toColorRef(RBX::BrickColor::closest(G3D::Color3uint8(GetRValue(clr), GetGValue(clr), GetBValue(clr))));
    RedrawParent();
}

CSize CRobloxControlColorSelector::GetSize(CDC* /*pDC*/)
{
    return CSize(260, 132);
}

CRect CRobloxControlColorSelector::GetRect(int nIndex) const
{
    int x = nIndex % 8, y = nIndex / 8;
    return CRect(CPoint(2 + m_rcControl.left + x * 32, 2 + m_rcControl.top + y * 32), CSize(32, 32));
}

int CRobloxControlColorSelector::HitTest(CPoint point) const
{
    int nCount = (int)colors.size();
    if (!m_rcControl.PtInRect(point))
        return -1;
    for (int i = 0; i < nCount; i++) {
        if (GetRect(i).PtInRect(point))
            return i;
    }
    return -1;
}

void CRobloxControlColorSelector::Draw(CDC* pDC)
{
    int nCount = (int)colors.size();
    for (int i = 0; i < nCount; i++) {
        CRect rcButton = GetRect(i);
        if (i == m_nSelected || colors[i].clrButton == m_clr) {
            BOOL bPressed = GetPressed() && i == m_nSelected;
            GetPaintManager()->DrawRectangle(pDC, rcButton, i == m_nSelected, bPressed, GetEnabled(),
                                             colors[i].clrButton == m_clr, FALSE, xtpBarTypeNormal, xtpBarPopup);
        }
        rcButton.DeflateRect(3, 3);
        if (GetEnabled())
            pDC->FillSolidRect(rcButton, colors[i].clrButton);
        pDC->Draw3dRect(rcButton, GetXtremeColor(COLOR_3DSHADOW), GetXtremeColor(COLOR_3DSHADOW));
    }
}

void CRobloxControlColorSelector::OnMouseMove(CPoint point)
{
    int nHit = HitTest(point);
    if (nHit != -1) {
        m_nSelected = nHit;
        RedrawParent();
    }
}

BOOL CRobloxControlColorSelector::OnSetSelected(int bSelected)
{
    if (!bSelected)
        m_nSelected = -1;
    return CXTPControl::OnSetSelected(bSelected);
}

void CRobloxControlColorSelector::OnExecute()
{
    if (m_nPressed != -1) {
        m_clr = colors[m_nPressed].clrButton;
        m_bColorPicked = true;
    }
    CXTPControl::OnExecute();
}

void CRobloxControlColorSelector::OnClick(BOOL bKeyboard, CPoint pt)
{
    if (!GetEnabled())
        return;
    int nHit = HitTest(pt);
    if (nHit == -1)
        return;
    m_nPressed = nHit;
    if (!bKeyboard)
        ClickToolBarButton();
    else
        OnExecute();
    m_nPressed = -1;
}

void CRobloxControlColorSelector::OnLButtonUp(CPoint point)
{
    if (GetEnabled() && m_pParent->GetPosition() == xtpBarPopup)
        OnClick(TRUE, point);
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<CRobloxControlColorSelector::CColorInfo> >;
template class std::_Vector_const_iterator<CRobloxControlColorSelector::CColorInfo,std::allocator<CRobloxControlColorSelector::CColorInfo> >;
template class std::_Vector_iterator<CRobloxControlColorSelector::CColorInfo,std::allocator<CRobloxControlColorSelector::CColorInfo> >;

// 0044a2c0 ?initializeEmptyDocument@CRobloxApp@@QAEXXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
void CRobloxApp::initializeEmptyDocument()
{
    void* p = m_pDocManager;
    void* q = *(void**)((char*)p + 0x20);
    void** vtbl = *(void***)q;
    void (__stdcall *fn)(int, int) = (void (__stdcall *)(int, int))vtbl[0x88 / 4];
    fn(0, 1);
}
