// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: 004236d0 is the shared_ptr<Instance> checked-conversion helper (it forwards to 00422fc0 with a false flag).
#include "CRobloxTreeCtrl.h"
#include "CRobloxApp.h"
#include "v8tree/Instance.h"
#include "v8datamodel/DataModel.h"

// INFERRED: 004236d0 (cdecl, hidden return slot): returns a shared_ptr<Instance> for the node's stored instance.
boost::shared_ptr<RBX::Instance> sub_004236d0(const boost::shared_ptr<RBX::Instance>& source);

void CRobloxTreeCtrl::OnLButtonDblClk(UINT flags, CPoint point)
{
    Default();
    if (flags & (MK_SHIFT | MK_CONTROL))
        return;
    HTREEITEM hitItem = HitTest(point, &flags);   // the target reuses the flags argument slot for the hit-test result
    if (!hitItem || !(flags & TVHT_ONITEM))
        return;
    CRobloxTreeCtrlNode* node = reinterpret_cast<CRobloxTreeCtrlNode*>(GetItemData(hitItem));
    if (!node)
        return;
    boost::shared_ptr<RBX::Instance> instance = sub_004236d0(node->instance);
    if (instance) {
        RBX::DataModel::Lock lock(getDataModel());
        static_cast<CRobloxApp*>(AfxGetApp())->apply(instance);
    }
}
