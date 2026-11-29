// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/ReportControl
#include "stdafx.h"
#include "Resource.h"
#include "Common/XTPResourceManager.h"
#include "Common/XTPDrawHelpers.h"
#include "Common/XTPImageManager.h"
#include "Common/XTPVC80Helpers.h"
#include "Common/XTPVC50Helpers.h"
#include "XTPReportPaintManager.h"
#include "XTPReportRow.h"
#include "XTPReportGroupRow.h"
#include "XTPReportColumn.h"
#include "XTPReportHeader.h"
#include "XTPReportControl.h"
#include "XTPReportInplaceControls.h"
#include "XTPReportColumns.h"
#include "XTPReportRecord.h"
#include "XTPReportHyperlink.h"
#define XTP_HLINK_SPACE_X   ((TCHAR)1)

CXTPFormulaMulDivC::CXTPFormulaMulDivC()
{
	m_nMultiplier = 1;
	m_nDivisor = 1;
	m_nConstant = 0;

}

CXTPFormulaMulDivC::~CXTPFormulaMulDivC()
{
}

int CXTPFormulaMulDivC::Calculate(int nY) const
{
	ASSERT((int)m_nDivisor);

	int nDiv = (int)m_nDivisor ? (int)m_nDivisor : (int)1;

	int nResult = nY * m_nMultiplier / nDiv + m_nConstant;

	return nResult;
}

void CXTPFormulaMulDivC::SetStandardValue(int nMul, int nDiv, int nC)
{
	m_nMultiplier = nMul;
	m_nDivisor = nDiv;
	m_nConstant = nC;
}

void CXTPFormulaMulDivC::GetStandardValue(int& rnMul, int& rnDiv, int& rnC)
{
	rnMul = m_nMultiplier;
	rnDiv = m_nDivisor;
	rnC = m_nConstant;
}

