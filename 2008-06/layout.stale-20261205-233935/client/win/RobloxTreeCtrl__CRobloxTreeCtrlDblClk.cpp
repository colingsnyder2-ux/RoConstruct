// =============================================================================
// RobloxTreeCtrl__CRobloxTreeCtrlDblClk.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/RobloxTreeCtrl__CRobloxTreeCtrlDblClk.cpp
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
