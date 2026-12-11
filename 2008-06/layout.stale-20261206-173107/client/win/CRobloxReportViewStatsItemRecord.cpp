// =============================================================================
// RobloxReportView__CRobloxReportViewStatsItemRecord.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/RobloxReportView__CRobloxReportViewStatsItemRecord.cpp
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

#include "CRobloxReportView.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Stats.h"

CRobloxReportView::CStatsItemRecord::CStatsItemRecord(boost::shared_ptr<RBX::Stats::Item> item, boost::shared_ptr<RBX::DataModel> dataModel)
    : MutexRef(dataModel)
    , item(item)
{
    AddItem(new CNameItem(item.get(), dataModel));
    AddItem(new CValueItem(item.get(), dataModel));
    RBX::DataModel::Lock lock(dataModel);
    RBX::Notifier<RBX::Instance, RBX::ChildAdded>::connect(item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
    RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::connect(item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
}

CRobloxReportView::CStatsItemRecord::CNameItem::CNameItem(RBX::Stats::Item* item, boost::shared_ptr<RBX::DataModel> dataModel)
    : MutexRef(dataModel)
    , item(item)
{
}

CRobloxReportView::CStatsItemRecord::CValueItem::CValueItem(RBX::Stats::Item* item, boost::shared_ptr<RBX::DataModel> dataModel)
    : MutexRef(dataModel)
    , item(item)
{
}

void CRobloxReportView::CStatsItemRecord::onMarshaledEvent(const RBX::Instance*, RBX::ChildAdded event)
{
    boost::shared_ptr<RBX::Stats::Item> child = boost::shared_dynamic_cast<RBX::Stats::Item>(event.child);
    if (child)
        GetChilds()->Add(new CStatsItemRecord(child, dataModel));
}

void CRobloxReportView::CStatsItemRecord::onMarshaledEvent(const RBX::Instance*, RBX::ChildRemoved event)
{
    for (int i = GetChilds()->GetCount() - 1; i >= 0; --i) {
        if (static_cast<CStatsItemRecord*>(GetChilds()->GetAt(i))->getItem() == event.child.get()) {
            GetChilds()->RemoveAt(i);
            break;
        }
    }
}

// The two bodies below use the declarations added to CRobloxReportView.h in batch 30 (~CStatsItemRecord,
// CNameItem::GetCaption). This unit compiles only once util/MarshaledListener.h loses its stray '}'.

CRobloxReportView::CStatsItemRecord::~CStatsItemRecord()
{
    RBX::DataModel::Lock lock(dataModel);
    RBX::Notifier<RBX::Instance, RBX::ChildAdded>::disconnect(item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildAdded>*>(this));
    RBX::Notifier<RBX::Instance, RBX::ChildRemoved>::disconnect(item, static_cast<RBX::Listener<RBX::Instance, RBX::ChildRemoved>*>(this));
}

CString CRobloxReportView::CStatsItemRecord::CNameItem::GetCaption(CXTPReportColumn*)
{
    RBX::DataModel::Lock lock(dataModel);
    return CString(item->getName().c_str());
}
