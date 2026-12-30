// RBXImage.cpp
// CMarshalWindow, CFileVersionInfo, CVersionInfo, and RBXImage resource loader.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "RobloxResource.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8xml/SerializerV2.h"
#include "CRobloxView.h"
#include "CWorkspace.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "rbxview/ViewG3D.h"
#include "v8tree/ServiceFind.h"
#include "VersionInfo.h"
#include "RBXImage.h"

// Non-polymorphic name retained from existing recovery; observed extent is 0x14.
class CFileVersionInfo {
    WORD m_wLang;
    WORD m_wCodePage;
    LPBYTE m_lpVersionData;
    LPVOID m_lpTranslation;
    UINT m_nTranslations;
    VS_FIXEDFILEINFO* m_pFixedInfo;
public:
    CFileVersionInfo();
    ~CFileVersionInfo() { Reset(); }
    void Reset();
    BOOL Create(const CString&);
    CString GetVersionInfo(const CString&);
    CString GetFileVersion();
};

namespace RBX
{
	namespace Reflection
	{
		template void MemberDescriptorContainer<PropertyDescriptor>::mergeMembers(
		    const MemberDescriptorContainer<PropertyDescriptor>*);
		template void MemberDescriptorContainer<SignalDescriptor>::mergeMembers(
		    const MemberDescriptorContainer<SignalDescriptor>*);
		template void MemberDescriptorContainer<FunctionDescriptor>::mergeMembers(
		    const MemberDescriptorContainer<FunctionDescriptor>*);
	}

	CMarshalWindow::CMarshalWindow(DWORD thread) : references(0)
	{
		threadId = thread;
		Create(NULL, NULL, NULL, WS_POPUP);
	}

	void CMarshalWindow::post(EventDataBase* event)
	{
		PostMessage(WM_USER + 101, 0, reinterpret_cast<LPARAM>(event));
	}

	CMarshalWindow::~CMarshalWindow() {}

	void CMarshalWindow::OnFinalMessage(HWND)
	{
		delete this;
	}

	// Executes and frees a posted event.
	LRESULT CMarshalWindow::OnMarshalEvent(UINT, WPARAM, LPARAM value, BOOL&)
	{
		EventDataBase* event = reinterpret_cast<EventDataBase*>(value);
		event->execute();
		delete event;
		return 0;
	}

	// Frees any events still queued when the window is destroyed.
	LRESULT CMarshalWindow::OnDestroy(UINT, WPARAM, LPARAM, BOOL& handled)
	{
		ATL::CCritSecLock lock(criticalSection);
		MSG message;
		for (HWND window = m_hWnd; ::PeekMessage(&message, window, WM_USER + 101, WM_USER + 101, PM_REMOVE);
		    window = m_hWnd)
		{
			delete reinterpret_cast<EventDataBase*>(message.lParam);
		}
		handled = FALSE;
		lock.Unlock();
		return 0;
	}

// util/MarshaledListener.h has a stray '}', so the two declarations are repeated here.

	extern std::map<DWORD, CMarshalWindow*> marshalWindows;
	extern ATL::CCriticalSection marshalRegistryLock;

	// Returns this thread's shared marshalling window, creating it on first use.
	CMarshalWindow* __cdecl acquireMarshalWindow()
	{
		ATL::CCritSecLock lock(marshalRegistryLock);
		DWORD thread = GetCurrentThreadId();
		std::map<DWORD, CMarshalWindow*>::iterator it = marshalWindows.find(thread);
		if (it != marshalWindows.end())
		{
			++it->second->references;
			CMarshalWindow* result = it->second;
			lock.Unlock();
			return result;
		}
		CMarshalWindow* result = new CMarshalWindow(thread);
		marshalWindows[thread] = result;
		++result->references;
		lock.Unlock();
		return result;
	}

	// Drops a reference and destroys the marshalling window when none remain.
	void __cdecl releaseMarshalWindow(CMarshalWindow* window)
	{
		ATL::CCritSecLock lock(marshalRegistryLock);
		if (--window->references == 0)
		{
			marshalWindows.erase(window->threadId);
			window->DestroyWindow();
		}
	}

	std::map<DWORD, CMarshalWindow*> marshalWindows;
	ATL::CCriticalSection marshalRegistryLock;
}

// Frees the loaded version data.
void CFileVersionInfo::Reset()
{
	m_pFixedInfo = NULL;
	if (m_lpVersionData)
	{
		delete[] m_lpVersionData;
		m_lpVersionData = NULL;
	}
	m_wLang = 0;
	m_wCodePage = 1252;
	m_lpTranslation = NULL;
	m_nTranslations = 0;
}

// Loads the version resource of a file and picks its language.
BOOL CFileVersionInfo::Create(const CString& strFileName)
{
	Reset();
	CString strPath(strFileName);
	BOOL bRet = FALSE;
	DWORD dwHandle = 0;
	DWORD dwSize = GetFileVersionInfoSize(strPath.GetBuffer(), &dwHandle);
	if (dwSize)
	{
		m_lpVersionData = new BYTE[dwSize];
		if (GetFileVersionInfo(strPath.GetBuffer(), dwHandle, dwSize, m_lpVersionData))
		{
			UINT uLen = 0;
			if (VerQueryValue(m_lpVersionData, "\\", (LPVOID*)&m_pFixedInfo, &uLen))
			{
				if (VerQueryValue(m_lpVersionData, "\\VarFileInfo\\Translation", &m_lpTranslation, &uLen) && uLen >= 4)
				{
					m_nTranslations = uLen / 4;
					m_wLang = ((WORD*)m_lpTranslation)[0];
					m_wCodePage = ((WORD*)m_lpTranslation)[1];
				}
				bRet = TRUE;
			}
		}
	}
	if (!bRet && m_lpVersionData)
	{
		delete[] m_lpVersionData;
		m_lpVersionData = NULL;
	}
	return bRet;
}

// Returns one named version string.
CString CFileVersionInfo::GetVersionInfo(const CString& name)
{
	CString result;
	CString path;
	path.Format("\\StringFileInfo\\%04x%04x\\%s", m_wLang, m_wCodePage, *(const char* const*)&name);
	LPVOID value = NULL;
	UINT length = 0;
	if (VerQueryValue(m_lpVersionData, path.GetBuffer(), &value, &length))
		result = static_cast<LPCTSTR>(value);
	return result;
}

CString CFileVersionInfo::GetFileVersion()
{
	CString name("FileVersion");
	return GetVersionInfo(name);
}

CVersionInfo::CVersionInfo() : m_wLangID(0), m_pVerData(NULL)
{
	Unload();
}

// Frees the loaded version data.
void CVersionInfo::Unload()
{
	m_pffi = NULL;
	if (m_pVerData)
	{
		delete[] m_pVerData;
		m_pVerData = NULL;
	}
	m_wLangID = 0;
	m_wCharset = 1252;
	m_pTranslations = NULL;
	m_nTranslations = 0;
}

CVersionInfo::~CVersionInfo()
{
	Unload();
}

// Loads version info for a loaded module.
int CVersionInfo::Load(HINSTANCE module)
{
	char name[500];
	GetModuleFileName(module, name, sizeof(name));
	CString file(name);
	return Load(file);
}

// Loads version info for a file path.
int CVersionInfo::Load(const CString& fileName)
{
	m_pffi = NULL;
	if (m_pVerData)
	{
		delete[] m_pVerData;
		m_pVerData = NULL;
	}
	m_wLangID = 0;
	m_wCharset = 1252;
	m_pTranslations = NULL;
	m_nTranslations = 0;
	CString file(fileName);
	int result = 0;
	DWORD handle = 0;
	DWORD size = GetFileVersionInfoSize(file.GetBuffer(), &handle);
	if (size)
	{
		m_pVerData = new BYTE[size];
		if (GetFileVersionInfo(file.GetBuffer(), handle, size, m_pVerData))
		{
			UINT length = 0;
			if (VerQueryValue(m_pVerData, "\\", (LPVOID*)&m_pffi, &length))
			{
				if (VerQueryValue(m_pVerData, "\\VarFileInfo\\Translation", (LPVOID*)&m_pTranslations, &length) &&
				    length >= 4)
				{
					m_nTranslations = length / 4;
					m_wLangID = m_pTranslations[0].m_wLangID;
					m_wCharset = m_pTranslations[0].m_wCodePage;
				}
				result = 1;
			}
		}
	}
	if (!result && m_pVerData)
	{
		delete[] m_pVerData;
		m_pVerData = NULL;
	}
	return result;
}

// Returns one version string by key.
CString CVersionInfo::GetValue(const CString& key)
{
	CString result;
	CString query;
	query.Format("\\StringFileInfo\\%04x%04x\\%s", m_wLangID, m_wCharset, key);
	LPCTSTR value = NULL;
	UINT length = 0;
	if (VerQueryValue(m_pVerData, query.GetBuffer(), (LPVOID*)&value, &length))
		result = value;
	return result;
}

CString CVersionInfo::GetFileVersionAsString()
{
	CString key("FileVersion");
	return GetValue(key);
}

// Initialises an empty image.
RBXImage::RBXImage() throw()
{
	m_hBitmap = NULL;
	m_pBits = NULL;
	m_nWidth = 0;
	m_nHeight = 0;
	m_nPitch = 0;
	m_nBPP = 0;
	m_bIsDIBSection = false;
	m_bHasAlphaChannel = false;
	m_iTransparentColor = -1;
	m_hDC = NULL;
	m_nDCRefCount = 0;
	m_hOldBitmap = NULL;
}

RBXImage::~RBXImage() throw()
{
	Destroy();
}

void* RBXImage::GetPixelAddress(int x, int y) throw()
{
	return (void*)(((m_nBPP * x) / 8) + (m_nPitch * y) + (int)m_pBits);
}

RBXImage::operator HBITMAP() const throw()
{
	return m_hBitmap;
}

int RBXImage::GetWidth() const throw()
{
	return m_nWidth;
}

BOOL RBXImage::Create(int nWidth, int nHeight, int nBPP, DWORD dwFlags) throw()
{
	return CreateEx(nWidth, nHeight, nBPP, BI_RGB, NULL, dwFlags);
}

// Creates a DIB section of a given size, depth and compression.
BOOL RBXImage::CreateEx(
    int nWidth, int nHeight, int nBPP, DWORD eCompression, const DWORD* pdwBitfields, DWORD dwFlags) throw()
{
	USES_ATL_SAFE_ALLOCA;
	LPBITMAPINFO pbmi;
	HBITMAP hBitmap;

	pbmi = (LPBITMAPINFO)_ATL_SAFE_ALLOCA(
	    sizeof(BITMAPINFOHEADER) + sizeof(RGBQUAD) * 256, _ATL_SAFE_ALLOCA_DEF_THRESHOLD);
	if (pbmi == NULL)
		return FALSE;

	memset(&pbmi->bmiHeader, 0, sizeof(pbmi->bmiHeader));
	pbmi->bmiHeader.biSize = sizeof(pbmi->bmiHeader);
	pbmi->bmiHeader.biWidth = nWidth;
	pbmi->bmiHeader.biHeight = nHeight;
	pbmi->bmiHeader.biPlanes = 1;
	pbmi->bmiHeader.biBitCount = USHORT(nBPP);
	pbmi->bmiHeader.biCompression = eCompression;
	if (nBPP <= 8)
	{
		memset(pbmi->bmiColors, 0, 256 * sizeof(RGBQUAD));
	}
	else
	{
		if (eCompression == BI_BITFIELDS)
		{
			memcpy(pbmi->bmiColors, pdwBitfields, 3 * sizeof(DWORD));
		}
	}

	hBitmap = ::CreateDIBSection(NULL, pbmi, DIB_RGB_COLORS, &m_pBits, NULL, 0);
	if (hBitmap == NULL)
	{
		return FALSE;
	}

	Attach(hBitmap, (nHeight < 0) ? DIBOR_TOPDOWN : DIBOR_BOTTOMUP);

	if (dwFlags & createAlphaChannel)
	{
		m_bHasAlphaChannel = true;
	}

	return TRUE;
}

// Reads size, depth and pixel layout from the attached bitmap.
void RBXImage::UpdateBitmapInfo(DIBOrientation eOrientation)
{
	DIBSECTION dibsection;
	int nBytes;

	nBytes = ::GetObject(m_hBitmap, sizeof(DIBSECTION), &dibsection);
	if (nBytes == sizeof(DIBSECTION))
	{
		m_bIsDIBSection = true;
		m_nWidth = dibsection.dsBmih.biWidth;
		m_nHeight = abs(dibsection.dsBmih.biHeight);
		m_nBPP = dibsection.dsBmih.biBitCount;
		m_nPitch = ComputePitch(m_nWidth, m_nBPP);
		m_pBits = dibsection.dsBm.bmBits;
		if (eOrientation == DIBOR_DEFAULT)
		{
			eOrientation = (dibsection.dsBmih.biHeight > 0) ? DIBOR_BOTTOMUP : DIBOR_TOPDOWN;
		}
		if (eOrientation == DIBOR_BOTTOMUP)
		{
			m_pBits = LPBYTE(m_pBits) + ((m_nHeight - 1) * m_nPitch);
			m_nPitch = -m_nPitch;
		}
	}
	else
	{
		// Non-DIBSection
		m_bIsDIBSection = false;
		m_nWidth = dibsection.dsBm.bmWidth;
		m_nHeight = dibsection.dsBm.bmHeight;
		m_nBPP = dibsection.dsBm.bmBitsPixel;
		m_nPitch = 0;
		m_pBits = 0;
	}
	m_iTransparentColor = -1;
	m_bHasAlphaChannel = false;
}
