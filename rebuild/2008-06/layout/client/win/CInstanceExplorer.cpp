// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/std-noinline-string /D__LAYOUT_OVERLAY__ /D__REGISTRY_TAG_9bf944efb9__
// =============================================================================
// InstanceExplorer__CInstanceExplorer.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/CInstanceExplorer.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#undef NOMINMAX
#include "CInstanceExplorer.h"
#include "CSettingsExplorer.h"
#include "v8datamodel/Selection.h"
#include <boost/get_pointer.hpp>
#include "v8datamodel/GlobalSettings.h"

IMPLEMENT_DYNCREATE(CInstanceExplorer, CXTPReportView)

BEGIN_MESSAGE_MAP(CInstanceExplorer, CXTPReportView)
    ON_WM_CREATE()
    ON_NOTIFY(XTP_NM_REPORT_SELCHANGED, XTP_ID_REPORT_CONTROL, OnReportSelChanged)
END_MESSAGE_MAP()

namespace {
template<class T>
class ScopedAssign {
    T& value;
    T oldValue;
public:
    ScopedAssign(T& target, const T& newValue) : value(target), oldValue(target) { value = newValue; }
    ~ScopedAssign() { value = oldValue; }
};
}

CInstanceExplorer::CInstanceExplorer()
    : populating(false)
{
}

CInstanceExplorer::~CInstanceExplorer()
{
    setRoot(NULL);
}

int CInstanceExplorer::OnCreate(LPCREATESTRUCT cs)
{
    if (CXTPReportView::OnCreate(cs) == -1)
        return -1;
    CXTPReportControl& control = GetReportCtrl();
    control.GetReportHeader()->AllowColumnSort(TRUE);
    control.GetReportHeader()->AllowColumnRemove(FALSE);
    control.GetReportHeader()->SetAutoColumnSizing(TRUE);
    CXTPReportColumn* name = control.AddColumn(new CXTPReportColumn(0, _T("Name"), 300));
    name->SetTreeColumn(TRUE);
    name->SetEditable(FALSE);
    return 0;
}

void CInstanceExplorer::setRoot(RBX::Instance* instance)
{
    ScopedAssign<bool> assign(populating, true);
    RBX::Notifier<RBX::Instance, RBX::DescendantAdded>::disconnect(
        root,
        static_cast<RBX::Listener<RBX::Instance, RBX::DescendantAdded>*>(this));
    RBX::Notifier<RBX::Instance, RBX::DescendantRemoving>::disconnect(
        root,
        static_cast<RBX::Listener<RBX::Instance, RBX::DescendantRemoving>*>(this));
    GetReportCtrl().GetRecords()->RemoveAll();
    root = RBX::shared_from(instance);
    RBX::Notifier<RBX::Instance, RBX::DescendantAdded>::connect(
        root,
        static_cast<RBX::Listener<RBX::Instance, RBX::DescendantAdded>*>(this));
    RBX::Notifier<RBX::Instance, RBX::DescendantRemoving>::connect(
        root,
        static_cast<RBX::Listener<RBX::Instance, RBX::DescendantRemoving>*>(this));
    GetReportCtrl().Populate();
}

void CInstanceExplorer::onMarshaledEvent(const RBX::Instance*, RBX::DescendantAdded event)
{
    GetReportCtrl().AddRecord(new CInstanceRecord(RBX::shared_from(event.instance.get())));
    populate();
}

void CInstanceExplorer::onMarshaledEvent(const RBX::Instance*, RBX::DescendantRemoving event)
{
    CXTPReportRecords* records = GetReportCtrl().GetRecords();
    for (int i = records->GetCount() - 1; i >= 0; --i) {
        CInstanceRecord* record = static_cast<CInstanceRecord*>(records->GetAt(i));
        if (record->instance.get() == event.instance.get()) {
            records->RemoveAt(i);
            break;
        }
    }
    populate();
}

void CInstanceExplorer::OnReportSelChanged(NMHDR*, LRESULT*)
{
    RBX::Selection* selection = RBX::ServiceProvider::create<RBX::Selection>(root.get());
    std::vector<RBX::Instance*> instances;
    CXTPReportSelectedRows* rows = GetReportCtrl().GetSelectedRows();
    POSITION position = rows->GetFirstSelectedRowPosition();
    while (position) {
        CInstanceRecord* record = static_cast<CInstanceRecord*>(rows->GetNextSelectedRow(position)->GetRecord());
        instances.push_back(record->instance.get());
    }
    selection->setSelection(instances.begin(), instances.end());
}

CInstanceRecord::CInstanceRecord(boost::shared_ptr<RBX::Instance> instance)
    : instance(instance)
{
    AddItem(new CNameItem(instance.get()));
    AddItem(new CXTPReportRecordItemText(instance->getClassName().c_str()));
}

CInstanceRecord::~CInstanceRecord()
{
}

CString CInstanceRecord::CNameItem::GetCaption(CXTPReportColumn*)
{
    return instance->getName().c_str();
}

// IMPLEMENT_DYNCREATE(CSettingsExplorer, CInstanceExplorer) is in SettingsDialog.cpp (original 00466b70..00466b90).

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
