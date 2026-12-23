// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CRobloxReportView.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Stats.h"
#include "CRobloxDoc.h"

namespace RBX { class RunService; }

void CRobloxReportView::onMarshaledEvent(const RBX::Instance*, RBX::ChildAdded event)
{
    CXTPReportControl& control = GetReportCtrl();
    boost::shared_ptr<RBX::Stats::Item> item = boost::shared_dynamic_cast<RBX::Stats::Item>(event.child);
    if (!item)
        return;
    CStatsItemRecord* record = new CStatsItemRecord(item, dataModel);
    record->SetExpanded(TRUE);
    control.AddRecord(record);
}
