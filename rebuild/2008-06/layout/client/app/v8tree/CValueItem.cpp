// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CRobloxReportView.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Stats.h"

CRobloxReportView::CStatsItemRecord::CValueItem::~CValueItem() {}

namespace RBX
{
	namespace Stats
	{
		const std::string& Item::getStringValue()
		{
			update();
			return sValue;
		}
	}
}

CString CRobloxReportView::CStatsItemRecord::CValueItem::GetCaption(CXTPReportColumn*)
{
	RBX::DataModel::Lock lock(dataModel);
	return CString(item->getStringValue().c_str());
}
