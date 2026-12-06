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

CXTColorBase::CXTColorBase()
{
	m_nLum = 0.0;
	m_nSat = 0.0;
	m_nHue = 0.0;
	m_ptMousePos = CPoint(0, 0);
	m_bPreSubclassInit = true;
}

CXTColorBase::~CXTColorBase()
{
}

CXTColorBase::FocusedControl CXTColorBase::m_eHasFocus = focusNone;

BEGIN_MESSAGE_MAP(CXTColorBase, CStatic)
	//{{AFX_MSG_MAP(CXTColorBase)
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CXTColorBase message handlers

bool CXTColorBase::Init()
{
	if (::IsWindow(m_hWnd))
	{
		// Set the style to SS_NOTIFY.
		DWORD dwStyle = ::GetWindowLong(m_hWnd, GWL_STYLE);
		::SetWindowLong(m_hWnd, GWL_STYLE, dwStyle | SS_NOTIFY);

		return true;
	}

	return false;
}

void CXTColorBase::PreSubclassWindow()
{
	CWnd::PreSubclassWindow();

	if (m_bPreSubclassInit)
	{
		// Initialize the control.
		Init();
	}
}

int CXTColorBase::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// Initialize the control.
	Init();

	return 0;
}

BOOL CXTColorBase::PreCreateWindow(CREATESTRUCT& cs)
{
	if (!CWnd::PreCreateWindow(cs))
		return FALSE;

	// When creating controls dynamically Init() must
	// be called from OnCreate() and not from
	// PreSubclassWindow().

	m_bPreSubclassInit = false;

	return TRUE;
}

void CXTColorBase::OnLButtonDown(UINT nFlags, CPoint point)
{
	CWnd::OnLButtonDown(nFlags, point);
	SetCapture();
	UpdateCursorPos(point);

	if (GetFocus() != this)
	{
		SetFocus();
	}
}

void CXTColorBase::OnLButtonUp(UINT nFlags, CPoint point)
{
	ReleaseCapture();
	CStatic::OnLButtonUp(nFlags, point);
}

void CXTColorBase::OnMouseMove(UINT nFlags, CPoint point)
{
	CWnd::OnMouseMove(nFlags, point);

	if (nFlags & MK_LBUTTON)
	{
		UpdateCursorPos(point);

		if (GetFocus() != this)
		{
			SetFocus();
		}
	}
}

void CXTColorBase::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	CStatic::OnLButtonDblClk(nFlags, point);

	UpdateCursorPos(point);

	CPropertyPage* pParentPage = (CPropertyPage*)GetParent();
	ASSERT_VALID(pParentPage);

	CPropertySheet* pParentSheet = (CPropertySheet*)pParentPage->GetParent();
	ASSERT_VALID(pParentSheet);

	pParentSheet->EndDialog(IDOK);
}

void CXTColorBase::UpdateCursorPos(CPoint /*point*/)
{

}

COLORREF CXTColorBase::HLStoRGB(double h, double l, double s)
{
	return CXTColorRef::fromHSL(h, s, l);
}

void CXTColorBase::RGBtoHSL(COLORREF color, double* h, double* s, double* l)
{
	CXTColorRef(color).toHSL(*h, *s, *l);
}

