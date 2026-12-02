// =============================================================================
// CXTPFormulaMulDivC.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CXTPFormulaMulDivC.cpp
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

