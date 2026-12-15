#include "CSettingsDialog.h"
#include "CSettingsExplorer.h"
#include "v8datamodel/GlobalSettings.h"
#include "v8datamodel/Selection.h"

IMPLEMENT_DYNCREATE(CSettingsDialog, CDialog)
// CSettingsExplorer's runtime class is in this unit: GetRuntimeClass 00466b80 and CreateObject 00466b90 follow
// CSettingsDialog::GetRuntimeClass 00466b60, and its base getter 00466b70 is `jmp` to CInstanceExplorer's
// GetThisClass (CInstanceExplorer is another TU). Its vtables 0081bdcc..0081bdf4 sit in this unit's .rdata.
IMPLEMENT_DYNCREATE(CSettingsExplorer, CInstanceExplorer)

BEGIN_MESSAGE_MAP(CSettingsDialog, CDialog)
    ON_BN_CLICKED(1002, &CSettingsDialog::OnResetSettings)
END_MESSAGE_MAP()

// Original 00466e10.
CSettingsDialog::CSettingsDialog(CWnd* parent)
    : CDialog(122, parent),
      explorer(NULL)
{
}

// Original 00466ca0.
CSettingsDialog::~CSettingsDialog() {}

// Original 00466c00.
void CSettingsDialog::OnResetSettings()
{
    AfxMessageBox(143, MB_ICONINFORMATION);
    RBX::GlobalSettings::singleton()->eraseSettingsStore();
    EndDialog(IDCANCEL);
}

// Original 00467030.
BOOL CSettingsDialog::OnInitDialog()
{
    if (!CDialog::OnInitDialog())
        return FALSE;
    if (!splitter.CreateStatic(this, 1, 2))
        return FALSE;
    if (!splitter.CreateView(0, 0, const_cast<CRuntimeClass*>(&CSettingsExplorer::classCSettingsExplorer), CSize(200, 200), NULL))
        return FALSE;
    explorer = (CSettingsExplorer*)splitter.GetPane(0, 0);
    explorer->setRoot(RBX::GlobalSettings::singleton().get());
    propGrid.Create(CRect(0, 0, 0, 0), &splitter, splitter.IdFromRowCol(0, 1));
    RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(RBX::GlobalSettings::singleton().get());
    propGrid.setSelection(selection);
    {
        CRect rect;
        GetDlgItem(1001)->GetWindowRect(&rect);
        ScreenToClient(&rect);
        splitter.MoveWindow(&rect);
    }
    return TRUE;
}
