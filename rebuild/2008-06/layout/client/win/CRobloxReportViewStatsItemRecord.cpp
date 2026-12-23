// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
