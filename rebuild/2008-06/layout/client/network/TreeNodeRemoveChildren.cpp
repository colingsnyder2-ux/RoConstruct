// =============================================================================
// TreeNodeRemoveChildren.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/TreeNodeRemoveChildren.cpp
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

#include "CRobloxTreeCtrl.h"
#include <algorithm>
#include <vector>

typedef std::vector<CRobloxTreeCtrlNode*> NodeVector;
struct CollectRemovedNode {
    typedef void (NodeVector::*Callback)(CRobloxTreeCtrlNode* const&);
    Callback callback;
    NodeVector* values;
    CollectRemovedNode(Callback method, NodeVector* target) : callback(method), values(target) {}
    void operator()(CRobloxTreeCtrlNode* const& node) const { (values->*callback)(node); }
};

void CRobloxTreeCtrlNode::removeChildren()
{
    NodeVector values;
    {
        boost::recursive_mutex::scoped_lock lock(tree->mutex);
        std::for_each(removedChildren.begin(), removedChildren.end(),
            CollectRemovedNode(&NodeVector::push_back, &values));
        removedChildren.clear();
    }
    for (NodeVector::iterator it = values.begin(); it != values.end(); ++it)
        tree->DeleteItem((*it)->item);
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Container_base_aux_alloc_real<std::allocator<CRobloxTreeCtrlNode *> >;
template class std::_Tree<std::_Tset_traits<CRobloxTreeCtrlNode *,std::less<CRobloxTreeCtrlNode *>,std::allocator<CRobloxTreeCtrlNode *>,0> >;
template class std::_Vector_const_iterator<CRobloxTreeCtrlNode *,std::allocator<CRobloxTreeCtrlNode *> >;
template class std::_Vector_iterator<CRobloxTreeCtrlNode *,std::allocator<CRobloxTreeCtrlNode *> >;
template class std::vector<CRobloxTreeCtrlNode *,std::allocator<CRobloxTreeCtrlNode *> >;
