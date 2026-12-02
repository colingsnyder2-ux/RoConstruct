// =============================================================================
// CXTPOffice2007Images.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CXTPOffice2007Images.cpp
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

// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Common
#include "stdafx.h"
#include "XTPImageManager.h"
#include "XTPColorManager.h"
#include "XTPResourceManager.h"
#include "XTPDrawHelpers.h"
#include "XTPVC50Helpers.h"
#include "XTPVC80Helpers.h"
#include "XTPOffice2007Image.h"
#define TILE_VERTICAL     1
#define TILE_HORIZONTAL   2
#define TILE_ALL          3
#define XTP_OFFICE2007_IMAGES_HASH_TABLE_SIZE 199

CXTPOffice2007Images::CXTPOffice2007Images()
{
	m_mapImages.InitHashTable(XTP_OFFICE2007_IMAGES_HASH_TABLE_SIZE, FALSE);

	m_bFreeOnRelease = FALSE;
	m_hResource = 0;
	m_lpTextFile = 0;
	m_lpTextFileEnd = 0;

	SetHandle(AfxGetInstanceHandle());
}

CXTPOffice2007Images* AFX_CDECL XTPOffice2007Images()
{
	static CXTPOffice2007Images images;
	return &images;
}

CXTPOffice2007Images::~CXTPOffice2007Images()
{
	RemoveAll();

	if (m_hResource && m_bFreeOnRelease)
	{
		FreeLibrary(m_hResource);
	}
}

void CXTPOffice2007Images::RemoveAll()
{
	CString strImageFile;
	CXTPOffice2007Image* pImage;

	POSITION pos = m_mapImages.GetStartPosition();
	while (pos != NULL)
	{
		m_mapImages.GetNextAssoc( pos, strImageFile, (void*&)pImage);
		CMDTARGET_RELEASE(pImage);
	}
	m_mapImages.RemoveAll();
}

CString CXTPOffice2007Images::_ImageNameToResourceName(CString strImageFile)
{
	CString strImage = GetImageString(_T("Images"), strImageFile);

	if (!strImage.IsEmpty())
	{
		strImageFile = strImage;
	}

	REPLACE_S(strImageFile, _T('.'), _T('_'));
	REPLACE_S(strImageFile, _T('\\'), _T('_'));

	return strImageFile;
}

CXTPOffice2007Image* CXTPOffice2007Images::LoadImage(CString strImageFile)
{
	strImageFile = _ImageNameToResourceName(strImageFile);

	CXTPOffice2007Image* pImage = new CXTPOffice2007Image();

	if (!pImage->LoadFile(m_hResource, strImageFile))
	{
		delete pImage;
		return NULL;
	}

	return pImage;
}

CXTPOffice2007Image* CXTPOffice2007Images::LoadFile(LPCTSTR lpszImageFile)
{
	CXTPLockGuard lock(m_cs);

	if (!m_hResource)
		return NULL;

	if (lpszImageFile == NULL)
		return NULL;

	CXTPOffice2007Image* pImage = 0;
	if (m_mapImages.Lookup(lpszImageFile, (void*&)pImage))
		return pImage;

	pImage = LoadImage(lpszImageFile);
	if (!pImage)
		return NULL;

	m_mapImages.SetAt(lpszImageFile, pImage);
	pImage->m_pCS = &m_cs;

	return pImage;
}

BOOL CXTPOffice2007Images::SetHandle(LPCTSTR lpszFile, LPCTSTR lpszIniFileName)
{
	HMODULE hModule = LoadLibrary(lpszFile);

	if (hModule)
	{
		m_strHandle = lpszFile;
		return SetHandle(hModule, lpszIniFileName, TRUE);
	}

	return SetHandle(AfxGetInstanceHandle(), lpszIniFileName);
}

BOOL CXTPOffice2007Images::IsValid() const
{
	return m_lpTextFile != NULL;
}

BOOL CALLBACK CXTPOffice2007Images::EnumResNameProc(HMODULE /*hModule*/,
	LPCTSTR /*lpszType*/, LPTSTR lpszName, LONG_PTR lParam)
{
	CString* pIniFileName = (CString*)lParam;
	*pIniFileName = lpszName;

	return FALSE;
}

HRSRC CXTPOffice2007Images::FindResourceIniFile(HMODULE hResource)
{
	CString strIniFileName;
	EnumResourceNames(hResource, _T("TEXTFILE"), &CXTPOffice2007Images::EnumResNameProc, (LONG_PTR)&strIniFileName);

	if (strIniFileName.IsEmpty())
		return 0;

	return FindResource(m_hResource, strIniFileName, _T("TEXTFILE"));
}

BOOL CXTPOffice2007Images::SetHandle(HMODULE hResource, LPCTSTR lpszIniFileName, BOOL bFreeOnRelease)
{
	if (m_hResource && m_bFreeOnRelease)
	{
		FreeLibrary(m_hResource);
	}
	CString strIniFileName(lpszIniFileName);

	if (strIniFileName.IsEmpty())
		strIniFileName = _T("OFFICE2007BLUE_INI");

	REPLACE_S(strIniFileName, _T('.'), _T('_'));

	m_hResource = hResource;
	m_bFreeOnRelease = bFreeOnRelease;

	m_lpTextFile = m_lpTextFileEnd = NULL;
	RemoveAll();

	HRSRC hRsrc = FindResource(m_hResource, strIniFileName, _T("TEXTFILE"));

	if (!hRsrc && lpszIniFileName == NULL)
	{
		hRsrc = FindResourceIniFile(hResource);
	}

	if (!hRsrc)
		return FALSE;

	HGLOBAL hResData = LoadResource(m_hResource, hRsrc);
	if (!hResData)
		return FALSE;

	m_lpTextFile = (LPSTR)LockResource(hResData);
	m_lpTextFileEnd = m_lpTextFile + SizeofResource(m_hResource, hRsrc);

	return TRUE;
}

BOOL CXTPOffice2007Images::InitResourceHandle(LPCTSTR lpszTestImageFile, LPCTSTR lpResType)
{
	CString strResourceName = _ImageNameToResourceName(lpszTestImageFile);

	HMODULE hResource = XTPResourceManager()->GetResourceHandle();
	if (hResource == 0)
		hResource = AfxGetInstanceHandle();

	if (!::FindResource(hResource, strResourceName, lpResType))
	{
		hResource = AfxFindResourceHandle(strResourceName, lpResType);
		if (!hResource)
			return FALSE;
	}

	SetHandle(hResource);
	return TRUE;
}

BOOL CXTPOffice2007Images::ReadString(CString& str, LPSTR& lpTextFile)
{
	ASSERT(lpTextFile);
	if (!lpTextFile)
		return FALSE;

	LPSTR pNextLine = strchr(lpTextFile, '\r');

	if (pNextLine == NULL || pNextLine > m_lpTextFileEnd)
		return FALSE;

	str = CONSTRUCT_S(lpTextFile, (int)(pNextLine - lpTextFile));
	lpTextFile = pNextLine + 1;
	if (lpTextFile[0] == '\n') lpTextFile = lpTextFile + 1;

	return TRUE;
}

COLORREF CXTPOffice2007Images::GetImageColor(CString strSectionName, CString strKeyName)
{
	CString strValue = GetImageValue(strSectionName, strKeyName);
	if (strValue.IsEmpty())
		return COLORREF_NULL;

	int r = 0, g = 0, b = 0;
	SCANF_S(strValue, _T("%i %i %i"), &r, &g, &b);
	COLORREF clrVal = RGB(r, g, b);
	return clrVal;

}

CString CXTPOffice2007Images::GetImageString(CString strSectionName, CString strKeyName)
{
	return GetImageValue(strSectionName, strKeyName);
}

CString CXTPOffice2007Images::GetImageValue(CString strSectionName, CString strKeyName)
{
	if (m_lpTextFile == NULL)
		return _T("");

	strSectionName.MakeUpper();
	strKeyName.MakeUpper();

	LPSTR lpTextFile = m_lpTextFile;
	CString str;

	BOOL bSectionFound = FALSE;

	while (ReadString(str, lpTextFile))
	{
		str.TrimLeft();

		int nCommentIndex = str.Find(_T(';'));

		if (nCommentIndex == 0)
			continue;

		if (nCommentIndex > 0)
		{
			str = str.Left(nCommentIndex);
		}

		if (str.IsEmpty())
			continue;

		str.MakeUpper();

		if (str[0] == _T('['))
		{
			if (bSectionFound)
			{
				return _T("");
			}

			CString strSchemaPart = str.Mid(1, str.GetLength() - 2);
			if (strSchemaPart == strSectionName)
			{
				bSectionFound = TRUE;
			}
		}
		else if (bSectionFound)
		{
			int nPos = str.Find(_T('='));
			if (nPos <= 0)
				continue;

			CString strProperty = str.Left(nPos);
			strProperty.TrimRight();

			if (strProperty != strKeyName)
				continue;

			CString strValue = str.Mid(nPos + 1);
			strValue.TrimLeft();
			strValue.TrimRight();

			return strValue;
		}
	}

	return _T("");
}

void CXTPOffice2007Images::RefreshSettings()
{
	CString str;

	LPSTR lpTextFile = m_lpTextFile;

	while (ReadString(str, lpTextFile))
	{
		str.TrimLeft();

		int nCommentIndex = str.Find(_T(';'));

		if (nCommentIndex == 0)
			continue;

		if (nCommentIndex > 0)
		{
			str = str.Left(nCommentIndex);
		}

		if (str.IsEmpty())
			continue;

		str.MakeUpper();
	}
}

