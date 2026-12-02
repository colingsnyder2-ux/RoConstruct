// =============================================================================
// CXTPCustomizeOptionsPage.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CXTPCustomizeOptionsPage.cpp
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

// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/CommandBars
#include "stdafx.h"
#include "Resource.h"
#include "Common/XTPResourceManager.h"
#include "Common/XTPDrawHelpers.h"
#include "XTPCustomizeOptionsPage.h"
#include "XTPCustomizeSheet.h"
#include "XTPToolBar.h"
#include "XTPCommandBars.h"

CXTPCustomizeOptionsPage::CXTPCustomizeOptionsPage(CXTPCustomizeSheet* pSheet) : CPropertyPage(CXTPCustomizeOptionsPage::IDD)
{
	CXTPCommandBars* pCommandBars = pSheet->GetCommandBars();
	CXTPCommandBarsOptions* pOptions = pCommandBars->GetCommandBarsOptions();

	m_bAlwaysShowFullMenus = pOptions->bAlwaysShowFullMenus;
	m_bShowFullAfterDelay = pOptions->bShowFullAfterDelay;
	m_bLargeIcons = pOptions->bLargeIcons;
	m_bToolBarScreenTips = pOptions->bToolBarScreenTips;
	m_bToolBarAccelTips = pOptions->bToolBarAccelTips;

	m_nAnimationType = pOptions->animationType;

	//{{AFX_DATA_INIT(CXTPCustomizeOptionsPage)
	//}}AFX_DATA_INIT
	m_pSheet = pSheet;

	//RevertResourceContext();
}

CXTPCustomizeOptionsPage::~CXTPCustomizeOptionsPage()
{
}

CXTPCommandBars* CXTPCustomizeOptionsPage::GetCommandBars() const
{
	ASSERT(m_pSheet && m_pSheet->GetCommandBars());
	return m_pSheet ? m_pSheet->GetCommandBars() : NULL;
}

void CXTPCustomizeOptionsPage::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);

	DDX_Control(pDX, XTP_IDC_COMBO_ANIMATION, m_comboAnimationType);
	DDX_CBIndex(pDX, XTP_IDC_COMBO_ANIMATION, m_nAnimationType);

	//{{AFX_DATA_MAP(CXTPCustomizeOptionsPage)
	DDX_Check(pDX, XTP_IDC_CHECK_FULL_MENUS, m_bAlwaysShowFullMenus);
	DDX_Check(pDX, XTP_IDC_CHECK_AFTERDELAY, m_bShowFullAfterDelay);
	DDX_Check(pDX, XTP_IDC_CHECK_LARGEICONS, m_bLargeIcons);
	DDX_Check(pDX, XTP_IDC_CHECK_SCREENTTIPS, m_bToolBarScreenTips);
	DDX_Check(pDX, XTP_IDC_CHECK_SHORTCUTS, m_bToolBarAccelTips);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CXTPCustomizeOptionsPage, CPropertyPage)
	//{{AFX_MSG_MAP(CXTPCustomizeOptionsPage)
	ON_BN_CLICKED(XTP_IDC_CHECK_FULL_MENUS, OnCheckFullMenus)
	ON_BN_CLICKED(XTP_IDC_CHECK_AFTERDELAY, OnCheckAfterdelay)
	ON_BN_CLICKED(XTP_IDC_CHECK_LARGEICONS, OnCheckLargeicons)
	ON_BN_CLICKED(XTP_IDC_CHECK_SCREENTTIPS, OnCheckScreenttips)
	ON_BN_CLICKED(XTP_IDC_CHECK_SHORTCUTS, OnCheckShortcuts)
	ON_BN_CLICKED(XTP_IDC_BUTTON_RESETDATA, OnResetData)
	ON_CBN_SELCHANGE(XTP_IDC_COMBO_ANIMATION, OnAnimationChanged)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CXTPCustomizeOptionsPage message handlers

void CXTPCustomizeOptionsPage::AddComboString(UINT nIDResource)
{
	CString str;
	XTPResourceManager()->LoadString(&str, nIDResource);

	m_comboAnimationType.AddString(str);
}

BOOL CXTPCustomizeOptionsPage::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	GetDlgItem(XTP_IDC_CHECK_AFTERDELAY)->EnableWindow(!m_bAlwaysShowFullMenus);
	GetDlgItem(XTP_IDC_CHECK_SHORTCUTS)->EnableWindow(m_bToolBarScreenTips);

	if (GetDlgItem(XTP_IDC_GROUP_PERSONALIZED))
		m_wndPersonalizedGroup.SubclassDlgItem(XTP_IDC_GROUP_PERSONALIZED, this);

	if (GetDlgItem(XTP_IDC_GROUP_OTHER))
		m_wndOtherGroup.SubclassDlgItem(XTP_IDC_GROUP_OTHER, this);

	// Add strings to animation combo box.
	AddComboString(XTP_IDS_ANIMATION_SYSDEF);
	AddComboString(XTP_IDS_ANIMATION_RANDOM);
	AddComboString(XTP_IDS_ANIMATION_UNFOLD);
	AddComboString(XTP_IDS_ANIMATION_SLIDE);
	AddComboString(XTP_IDS_ANIMATION_FADE);
	AddComboString(XTP_IDS_ANIMATION_NONE);

	// Ensure combo selection is made.
	UpdateData(FALSE);


	return TRUE;
}

void CXTPCustomizeOptionsPage::OnCheckFullMenus()
{
	UpdateData();
	GetDlgItem(XTP_IDC_CHECK_AFTERDELAY)->EnableWindow(!m_bAlwaysShowFullMenus);

	GetCommandBars()->GetCommandBarsOptions()->bAlwaysShowFullMenus = m_bAlwaysShowFullMenus;
}

void CXTPCustomizeOptionsPage::OnAnimationChanged()
{
	UpdateData();
	if (m_nAnimationType != CB_ERR)
	{
		GetCommandBars()->GetCommandBarsOptions()->animationType = (XTPAnimationType)m_nAnimationType;
	}
}

void CXTPCustomizeOptionsPage::OnCheckAfterdelay()
{
	UpdateData();
	GetCommandBars()->GetCommandBarsOptions()->bShowFullAfterDelay = m_bShowFullAfterDelay;
}

void CXTPCustomizeOptionsPage::OnCheckLargeicons()
{
	UpdateData();
	CXTPCommandBars* pCommandBars = m_pSheet->GetCommandBars();
	pCommandBars->GetCommandBarsOptions()->bLargeIcons = m_bLargeIcons;

	pCommandBars->RedrawCommandBars();
}

void CXTPCustomizeOptionsPage::OnCheckScreenttips()
{
	UpdateData();
	GetDlgItem(XTP_IDC_CHECK_SHORTCUTS)->EnableWindow(m_bToolBarScreenTips);
	GetCommandBars()->GetCommandBarsOptions()->bToolBarScreenTips = m_bToolBarScreenTips;

}

void CXTPCustomizeOptionsPage::OnCheckShortcuts()
{
	UpdateData();
	GetCommandBars()->GetCommandBarsOptions()->bToolBarAccelTips = m_bToolBarAccelTips;
}

void CXTPCustomizeOptionsPage::OnResetData()
{
	CString strPrompt;
	VERIFY(XTPResourceManager()->LoadString(&strPrompt, XTP_IDS_CONFIRM_RESETDATA));

	if (m_pSheet->MessageBox(strPrompt, MB_ICONWARNING | MB_YESNO | MB_DEFBUTTON2) == IDYES)
	{
		GetCommandBars()->ResetUsageData();
	}
}

