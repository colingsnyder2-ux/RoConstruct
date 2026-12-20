// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string
#include "CRobloxReportView.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Stats.h"

// Original 00456250 (183 B): CRobloxReportView::onMarshaledEvent(ChildRemoved), this = listener base at +0x39c.
// (CRobloxReportView.cpp mislabels its ChildAdded body with this address.) Removes the record whose item (+0xa8)
// is the removed instance, scanning the report records from the end.
void CRobloxReportView::onMarshaledEvent(const RBX::Instance*, RBX::ChildRemoved event)
{
    CXTPReportRecords* records = GetReportCtrl().GetRecords();
    for (int i = records->GetCount() - 1; i >= 0; --i) {
        if (static_cast<CStatsItemRecord*>(records->GetAt(i))->getItem() == event.child.get()) {
            records->RemoveAt(i);
            break;
        }
    }
}
