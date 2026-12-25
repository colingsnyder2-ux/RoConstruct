// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "AppLeaves2008/IDEDocManager2008.h"
#include "CRobloxDHtmlDialog.h"
#include "util/Http.h"
#include <exdispid.h>
#include "CRobloxApp.h"
#include "CRobloxCommandLineInfo.h"
#include "CRobloxControlColorSelector.h"
#include "v8datamodel/BrickColor.h"
#include <atlbase.h>
#include "ErrorUploaderState.h"
#include "util/standardout.h"
#include <boost/bind.hpp>

int nativeDHTMLWindowServiceSize()
{
	return sizeof(DHTMLWindowService);
}

int nativeDHTMLWindowServiceInstanceSize()
{
	return sizeof(RBX::Instance);
}

struct IDEDocManagerLayout : CIDEDocManager
{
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

int nativeIDEDocManagerSize()
{
	return sizeof(CIDEDocManager);
}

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

CRobloxDHtmlDialog::CRobloxDHtmlDialog(UINT dialog, UINT html, CWnd* parent) : CDHtmlDialog(dialog, html, parent)
{
	m_bUseHtmlTitle = TRUE;
	SetHostFlags(m_dwHostFlags | 0x01844013);
}

CRobloxDHtmlDialog::CRobloxDHtmlDialog(UINT dialog, const char* location, CWnd* parent)
    : CDHtmlDialog(dialog, 0x72, parent),
      url(location)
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

void CRobloxDHtmlDialog::BeforeNavigate2(
    LPDISPATCH browser, VARIANT* location, VARIANT*, VARIANT*, VARIANT*, VARIANT*, BOOL* cancel)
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

void reportDocumentException(const std::exception& error); // 00428850 (DocumentException.cpp)

BOOL CIDEDocManager::DoPromptFileName(
    CString& fileName, UINT nIDSTitle, DWORD lFlags, BOOL bOpenFileDialog, CDocTemplate* pTemplate)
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

namespace RBX
{
	const char* get_thread_name();
}

extern CRobloxApp theApp; // 0096dbe0 (ecx of the 00449bf0 call in 0044a170)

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

extern CString applicationBaseUrlText;

void nativeCommandLineBaseUrl(CString value)
{
	applicationBaseUrlText = value;
}

void CRobloxCommandLineInfo::ParseParam(const char* parameter, BOOL flag, BOOL last)
{
	if (flag28)
	{
		nativeCommandLineBaseUrl(parameter);
		flag28 = false;
		ParseLast(last);
		return;
	}
	if (flag29)
	{
		{
			std::string value(parameter);
			files.push_back(value);
		}
		flag29 = false;
		ParseLast(last);
		return;
	}
	if (flag)
	{
		if (CString("No3D").CompareNoCase(parameter) == 0)
		{
			noStartPage = true;
			ParseLast(last);
			return;
		}
		if (CString("Browser").CompareNoCase(parameter) == 0)
		{
			embeddedIde = true;
			ParseLast(last);
			return;
		}
		if (CString("BaseUrl").CompareNoCase(parameter) == 0)
		{
			flag28 = true;
			ParseLast(last);
			return;
		}
		if (CString("Script").CompareNoCase(parameter) == 0)
		{
			flag29 = true;
			ParseLast(last);
			return;
		}
	}
	CCommandLineInfo::ParseParam(parameter, flag, last);
}

CRobloxCommandLineInfo::CRobloxCommandLineInfo()
    : flag28(false),
      flag29(false),
      flag2a(false),
      flag2b(false),
      flag2c(false),
      flag2d(false),
      embeddedIde(false),
      noStartPage(false)
{
	if (__argc > 0)
	{
		std::string command;
		for (int i = 0; i < __argc; ++i)
		{
			if (i)
				command += " ";
			command += __argv[i];
		}
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, command.c_str());
	}
}

void destroyCommandLineInfo(CRobloxCommandLineInfo* info)
{
	info->CRobloxCommandLineInfo::~CRobloxCommandLineInfo();
}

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

CRobloxControlColorSelector::CRobloxControlColorSelector() : m_bColorPicked(false)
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
	for (int i = 0; i < nCount; i++)
	{
		if (GetRect(i).PtInRect(point))
			return i;
	}
	return -1;
}

void CRobloxControlColorSelector::Draw(CDC* pDC)
{
	int nCount = (int)colors.size();
	for (int i = 0; i < nCount; i++)
	{
		CRect rcButton = GetRect(i);
		if (i == m_nSelected || colors[i].clrButton == m_clr)
		{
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
	if (nHit != -1)
	{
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
	if (m_nPressed != -1)
	{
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

// INFERRED: standalone instance of std::basic_ostream<char>::sentry::~sentry (MSVC 2008 STL).
extern "C" void __fastcall fn_0044a3d0(std::ostream::sentry* self, int unusedEdx)
{
	self->~sentry();
}

template class std::_Vector_const_iterator<CRobloxControlColorSelector::CColorInfo,
    std::allocator<CRobloxControlColorSelector::CColorInfo> >;
template class std::_Vector_iterator<CRobloxControlColorSelector::CColorInfo,
    std::allocator<CRobloxControlColorSelector::CColorInfo> >;

template class boost::scoped_ptr<std::exception>;
template class std::_Container_base_aux_alloc_real<std::allocator<CRobloxControlColorSelector::CColorInfo> >;

#define _ATL_SINGLE_THREADED // n23 bdiff 00403f40/00402d20: target has no m_csMap lock calls

// Application registration helper called by CRobloxApp::InitInstance for AppRegister/AppUnregister.
// The target passes ATL::_pAtlModule, resource 103, and this two-entry APPID replacement map
// to CAtlModule::UpdateRegistryFromResourceS (004057f0).
void __stdcall nativeSetRegistrationMode(bool bRegister)
{
	ATL::_ATL_REGMAP_ENTRY regMapEntries[] = {{L"APPID", L"{A40F941A-3670-40DA-85B9-39A7F53511B9}"}, {NULL, NULL}};
	// INFERRED: the target forwards the full 32-bit bool argument slot without movzx.
	ATL::_pAtlModule->UpdateRegistryFromResourceS(103, *(BOOL*)&bRegister, regMapEntries);
}

ErrorUploader::ErrorUploader()
    : state(new data()),
      thread(boost::bind(&ErrorUploader::upload, state), "rbx_erroruploader")
{
}

inline ErrorUploader::~ErrorUploader() {}

RBX::worker_thread::work_result ErrorUploader::data::uploadNext(boost::shared_ptr<data> state)
{
	{
		std::string file;
		{
			boost::recursive_mutex::scoped_lock lock(state->sync);
			if (state->files.empty())
				return RBX::worker_thread::done;
			file = state->files.front();
		}
		try
		{
			std::string url = state->url + "?filename=" + file;
			std::fstream data(file.c_str(), std::ios_base::in | std::ios_base::binary);
			std::string response;
			RBX::Http(url).post(data, true, response);
		}
		catch (std::exception& e)
		{
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e);
		}
		{
			boost::recursive_mutex::scoped_lock lock(state->sync);
			state->files.pop();
		}
		return RBX::worker_thread::more;
	}
}
