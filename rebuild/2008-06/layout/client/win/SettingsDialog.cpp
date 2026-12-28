// SettingsDialog.cpp
// Studio settings dialog showing global settings in an explorer and property pane.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CSettingsDialog.h"
#include "RobloxResource.h"
#include "v8datamodel/GlobalSettings.h"
#include "v8datamodel/Selection.h"
#include "v8tree/ServiceFind.h"

IMPLEMENT_DYNCREATE(CSettingsDialog, CDialog)
IMPLEMENT_DYNCREATE(CSettingsExplorer, CInstanceExplorer)

BEGIN_MESSAGE_MAP(CSettingsDialog, CDialog)
ON_BN_CLICKED(IDC_RESETSETTINGS, &CSettingsDialog::OnResetSettings)
END_MESSAGE_MAP()

CSettingsDialog::CSettingsDialog(CWnd* parent) : CDialog(IDD_SETTINGS, parent), explorer(NULL) {}

CSettingsDialog::~CSettingsDialog() {}

// Deletes the stored settings and closes the dialog.
void CSettingsDialog::OnResetSettings()
{
	AfxMessageBox(IDS_RESETRESTARTREQUIRED, MB_ICONINFORMATION);
	RBX::GlobalSettings::singleton()->eraseSettingsStore();
	EndDialog(IDCANCEL);
}

// Builds the split view of settings tree and properties.
BOOL CSettingsDialog::OnInitDialog()
{
	if (!CDialog::OnInitDialog())
		return FALSE;
	if (!splitter.CreateStatic(this, 1, 2))
		return FALSE;
	if (!splitter.CreateView(
	        0, 0, const_cast<CRuntimeClass*>(&CSettingsExplorer::classCSettingsExplorer), CSize(200, 200), NULL))
		return FALSE;
	explorer = (CSettingsExplorer*)splitter.GetPane(0, 0);
	explorer->setRoot(RBX::GlobalSettings::singleton().get());
	propGrid.Create(CRect(0, 0, 0, 0), &splitter, splitter.IdFromRowCol(0, 1));
	RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(RBX::GlobalSettings::singleton().get());
	propGrid.setSelection(selection);
	{
		CRect rect;
		GetDlgItem(IDC_SETTINGSFRAME)->GetWindowRect(&rect);
		ScreenToClient(&rect);
		splitter.MoveWindow(&rect);
	}
	return TRUE;
}

// Warns, shows the settings dialog and saves the settings if accepted.
void showSettingsDialog(CWnd* parent)
{
	if (AfxMessageBox(IDS_SETTINGSWARNING, MB_OKCANCEL | MB_ICONEXCLAMATION) == IDOK)
	{
		CSettingsDialog dialog(parent);
		if (dialog.DoModal() == IDOK)
		{
			AfxMessageBox(IDS_RESTARTREQUIRED, MB_ICONINFORMATION);
			RBX::GlobalSettings::singleton()->saveState();
		}
	}
}

void CSettingsPropGrid::addProperty(
    const RBX::Reflection::ClassDescriptor* descriptor, const RBX::Reflection::PropertyDescriptor* property)
{
	if (property->owner != RBX::Instance::classDescriptor())
		CPropGrid::addProperty(descriptor, property);
}

void CSettingsExplorer::onEvent(const RBX::Instance* source, RBX::DescendantAdded event)
{
	if (dynamic_cast<RBX::GlobalSettings::Item*>(event.instance.get()))
		RBX::MarshaledListener<RBX::Instance, RBX::DescendantAdded>::onEvent(source, event);
}

void CSettingsExplorer::onEvent(const RBX::Instance* source, RBX::DescendantRemoving event)
{
	if (dynamic_cast<RBX::GlobalSettings::Item*>(event.instance.get()))
		RBX::MarshaledListener<RBX::Instance, RBX::DescendantRemoving>::onEvent(source, event);
}
