// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Controls
#include "stdafx.h"
#include "Common/XTPVC80Helpers.h"  // Visual Studio 2005 helper functions
#include "XTUtil.h"

CXTSplitPath::CXTSplitPath(LPCTSTR lpszPathBuffer/*= NULL*/)
{
	m_szDrive[0] = 0;
	m_szDir[0] = 0;
	m_szFName[0] = 0;
	m_szExt[0] = 0;

	if (lpszPathBuffer != NULL)
	{
		SplitPath(lpszPathBuffer);
	}
}

CXTSplitPath::~CXTSplitPath()
{

}

void CXTSplitPath::SplitPath(LPCTSTR lpszPathBuffer)
{
	SPLITPATH_S(lpszPathBuffer, m_szDrive, m_szDir, m_szFName, m_szExt);
}

CString CXTSplitPath::GetDrive() const
{
	return CString(m_szDrive);
}

CString CXTSplitPath::GetDir() const
{
	return CString(m_szDir);
}

CString CXTSplitPath::GetFName() const
{
	return CString(m_szFName);
}

CString CXTSplitPath::GetExt() const
{
	return CString(m_szExt);
}

CString CXTSplitPath::GetFullPath() const
{
	return GetDrive() + GetDir();
}

CString CXTSplitPath::GetFullName() const
{
	return GetFName() + GetExt();
}

