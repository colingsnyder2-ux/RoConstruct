// =============================================================================
// CXTColorPageCustom.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CXTColorPageCustom.cpp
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

// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Controls
#include "stdafx.h"
#include "Resource.h"
#include "Common/XTPDrawHelpers.h"
#include "Common/XTPColorManager.h"
#include "Common/XTPSystemHelpers.h"
#include "XTNotify.h"
#include "XTColorRef.h"
#include "XTColorDialog.h"
#include "XTColorPageCustom.h"
#define DEFAULT_LUMINANCE 0.50f

BEGIN_MESSAGE_MAP(CXTColorPageCustom, CPropertyPage)
	//{{AFX_MSG_MAP(CXTColorPageCustom)
	ON_EN_CHANGE(XT_IDC_EDIT_RED, OnChangeEdit)
	ON_EN_CHANGE(XT_IDC_EDIT_GREEN, OnChangeEdit)
	ON_EN_CHANGE(XT_IDC_EDIT_BLUE, OnChangeEdit)
	ON_EN_CHANGE(XT_IDC_EDIT_LUM, OnChangeEditLum)
	ON_EN_CHANGE(XT_IDC_EDIT_HUE, OnChangeEditHue)
	ON_EN_CHANGE(XT_IDC_EDIT_SAT, OnChangeEditSat)
	//}}AFX_MSG_MAP
	ON_MESSAGE(XTWM_UPDATECOLOR, OnUpdateColor)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CXTColorPageCustom construction/destruction

CXTColorPageCustom::CXTColorPageCustom(CXTColorDialog* pParentSheet)
	: CPropertyPage(CXTColorPageCustom::IDD)
{
	m_psp.dwFlags &= ~PSP_HASHELP;
	m_pParentSheet = pParentSheet;


	//{{AFX_DATA_INIT(CXTColorPageCustom)
	m_nR = 0;
	m_nB = 0;
	m_nG = 0;
	m_nH = 0;
	m_nL = 0;
	m_nS = 0;
	//}}AFX_DATA_INIT
}

CXTColorPageCustom::~CXTColorPageCustom()
{
}

void CXTColorPageCustom::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CXTColorPageCustom)
	DDX_Control(pDX, XT_IDC_CLR_WND, m_colorWnd);
	DDX_Control(pDX, XT_IDC_CLR_LUM, m_colorLum);
	DDX_Control(pDX, XT_IDC_TXT_SAT, m_txtSat);
	DDX_Control(pDX, XT_IDC_TXT_RED, m_txtRed);
	DDX_Control(pDX, XT_IDC_TXT_LUM, m_txtLum);
	DDX_Control(pDX, XT_IDC_TXT_HUE, m_txtHue);
	DDX_Control(pDX, XT_IDC_TXT_GREEN, m_txtGreen);
	DDX_Control(pDX, XT_IDC_TXT_BLUE, m_txtBlue);
	DDX_Control(pDX, XT_IDC_SPIN_SAT, m_spinSat);
	DDX_Control(pDX, XT_IDC_SPIN_RED, m_spinRed);
	DDX_Control(pDX, XT_IDC_SPIN_LUM, m_spinLum);
	DDX_Control(pDX, XT_IDC_SPIN_HUE, m_spinHue);
	DDX_Control(pDX, XT_IDC_SPIN_GREEN, m_spinGreen);
	DDX_Control(pDX, XT_IDC_SPIN_BLUE, m_spinBlue);
	DDX_Control(pDX, XT_IDC_EDIT_HUE, m_editHue);
	DDX_Control(pDX, XT_IDC_EDIT_GREEN, m_editGreen);
	DDX_Control(pDX, XT_IDC_EDIT_BLUE, m_editBlue);
	DDX_Control(pDX, XT_IDC_EDIT_LUM, m_editLum);
	DDX_Control(pDX, XT_IDC_EDIT_RED, m_editRed);
	DDX_Control(pDX, XT_IDC_EDIT_SAT, m_editSat);
	DDX_Text(pDX, XT_IDC_EDIT_RED, m_nR);
	DDV_MinMaxInt(pDX, m_nR, 0, 255);
	DDX_Text(pDX, XT_IDC_EDIT_BLUE, m_nB);
	DDV_MinMaxInt(pDX, m_nB, 0, 255);
	DDX_Text(pDX, XT_IDC_EDIT_GREEN, m_nG);
	DDV_MinMaxInt(pDX, m_nG, 0, 255);
	DDX_Text(pDX, XT_IDC_EDIT_HUE, m_nH);
	DDV_MinMaxInt(pDX, m_nH, 0, 255);
	DDX_Text(pDX, XT_IDC_EDIT_LUM, m_nL);
	DDV_MinMaxInt(pDX, m_nL, 0, 255);
	DDX_Text(pDX, XT_IDC_EDIT_SAT, m_nS);
	DDV_MinMaxInt(pDX, m_nS, 0, 255);
	//}}AFX_DATA_MAP
}

BOOL CXTColorPageCustom::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	// TODO: Add extra initialization here
	m_spinSat.SetBuddy(&m_editSat);
	m_spinSat.SetRange(0, 255);

	m_spinLum.SetBuddy(&m_editLum);
	m_spinLum.SetRange(0, 255);

	m_spinHue.SetBuddy(&m_editHue);
	m_spinHue.SetRange(0, 255);

	m_spinRed.SetBuddy(&m_editRed);
	m_spinRed.SetRange(0, 255);

	m_spinGreen.SetBuddy(&m_editGreen);
	m_spinGreen.SetRange(0, 255);

	m_spinBlue.SetBuddy(&m_editBlue);
	m_spinBlue.SetRange(0, 255);

	CRect rc;
	m_colorLum.GetWindowRect(&rc);
	ScreenToClient(rc);
	rc.InflateRect(0, 4);
	m_colorLum.MoveWindow(&rc);


	return TRUE;
}

BOOL CXTColorPageCustom::OnSetActive()
{
	COLORREF clr = m_pParentSheet->GetColor();
	RGBtoHSL(clr, &m_nL, &m_nS, &m_nH);

	m_colorWnd.SetColor((double)m_nH/255, (double)m_nS/255);
	m_colorLum.SetColor((double)m_nH/255, (double)m_nS/255);
	m_colorLum.SetLuminance((double)m_nL/255);

	UpdateRGB(clr);

	return CPropertyPage::OnSetActive();
}

void CXTColorPageCustom::OnChangeEdit()
{
	UpdateData();
	COLORREF clr = (COLORREF)RGB(m_nR, m_nG, m_nB);

	OnUpdateColor((WPARAM)clr, 0);
}

void CXTColorPageCustom::OnChangeEditLum()
{
	UpdateData();
	m_colorLum.SetLuminance((double)m_nL/255);

	COLORREF clr = m_colorLum.HLStoRGB((double)m_nH/255, (double)m_nL/255, (double)m_nS/255);

	if (clr != m_pParentSheet->GetColor())
		m_pParentSheet->SetNewColor(clr, FALSE);

	UpdateRGB(clr);
}

void CXTColorPageCustom::UpdateRGB(COLORREF clr)
{
	m_nR = GetRValue(clr);
	m_nG = GetGValue(clr);
	m_nB = GetBValue(clr);

	UpdateData(FALSE);
}

void CXTColorPageCustom::OnChangeEditHue()
{
	UpdateData();
	m_colorWnd.SetHue((double)m_nH/255);

	COLORREF clr = m_colorWnd.HLStoRGB((double)m_nH/255, (double)m_nL/255, (double)m_nS/255);

	m_colorLum.SetColor((double)m_nH/255, (double)m_nS/255);

	if (clr != m_pParentSheet->GetColor())
		m_pParentSheet->SetNewColor(clr, FALSE);

	UpdateRGB(clr);
}

void CXTColorPageCustom::OnChangeEditSat()
{
	UpdateData();
	m_colorWnd.SetSaturation((double)m_nS/255);

	COLORREF clr = m_colorWnd.HLStoRGB((double)m_nH/255, (double)m_nL/255, (double)m_nS/255);

	m_colorLum.SetColor((double)m_nH/255, (double)m_nS/255);

	if (clr != m_pParentSheet->GetColor())
		m_pParentSheet->SetNewColor(clr, FALSE);

	UpdateRGB(clr);
}

LRESULT CXTColorPageCustom::OnUpdateColor(WPARAM wParam, LPARAM lParam)
{
	COLORREF clr = (COLORREF)wParam;

	if ((HWND)lParam == m_colorWnd)
	{
		m_nS = int(m_colorWnd.m_nSat * 255);
		m_nH = int(m_colorWnd.m_nHue * 255);

		clr = m_colorWnd.HLStoRGB((double)m_nH/255, (double)m_nL/255, (double)m_nS/255);
		m_colorLum.SetColor((double)m_nH/255, (double)m_nS/255);
	}

	if ((HWND)lParam == m_colorLum)
	{
		m_nL = int(m_colorLum.m_nLum * 255);

		clr = m_colorWnd.HLStoRGB((double)m_nH/255, (double)m_nL/255, (double)m_nS/255);
	}

	if (lParam == 0)
	{
		RGBtoHSL(clr, &m_nL, &m_nS, &m_nH);

		m_colorWnd.SetColor((double)m_nH/255, (double)m_nS/255);
		m_colorLum.SetColor((double)m_nH/255, (double)m_nS/255);
		m_colorLum.SetLuminance((double)m_nL/255);
	}

	if (clr != m_pParentSheet->GetColor())
		m_pParentSheet->SetNewColor(clr, FALSE);

	UpdateRGB(clr);
	return 0;
}

void CXTColorPageCustom::RGBtoHSL(COLORREF color, int* lum, int* sat, int* hue)
{
	double r = (double)GetRValue(color)/255;
	double g = (double)GetGValue(color)/255;
	double b = (double)GetBValue(color)/255;

	double maxcolor = __max(r, __max(g, b));
	double mincolor = __min(r, __min(g, b));

	double l = (maxcolor + mincolor)/2;

	if (maxcolor == mincolor)
	{
		*hue = 0;
		*sat = 0;
	}
	else
	{
		double s;
		double h;

		if (l < 0.5)
			s = (maxcolor-mincolor)/(maxcolor + mincolor);
		else
			s = (maxcolor-mincolor)/(2.0-maxcolor-mincolor);

		if (r == maxcolor)
			h = (g-b)/(maxcolor-mincolor);
		else if (g == maxcolor)
			h = 2.0+(b-r)/(maxcolor-mincolor);
		else
			h = 4.0+(r-g)/(maxcolor-mincolor);

		h /= 6.0;
		if (h < 0.0)
			h += 1;

		*hue = (int)((double)h * 255);
		*sat = (int)((double)s * 255);
	}

	*lum = (int)((double)l * 255);
}

