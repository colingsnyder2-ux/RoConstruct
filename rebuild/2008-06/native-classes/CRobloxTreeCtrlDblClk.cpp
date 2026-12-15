// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-string
// 2008-06 native CRobloxTreeCtrl::OnLButtonDblClk 004237d0 (WM_LBUTTONDBLCLK): default processing, then (without MK_SHIFT /
// MK_CONTROL) a double click on an item opens the node's instance in the script editor: the node's instance is converted
// by 004236d0, the data model locked (DataModel::Lock 00411b40 from getDataModel(), slot 85) and CRobloxApp::apply 0044ae00
// called with the instance.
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
