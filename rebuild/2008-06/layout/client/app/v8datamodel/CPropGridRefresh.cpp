// =============================================================================
// CPropGridRefresh.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/CPropGridRefresh.cpp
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

#include "CPropGrid.h"
#include "v8datamodel/DataModel.h"
#include <algorithm>
#include <functional>

LRESULT CPropGrid::OnUpdate(WPARAM, LPARAM)
{
    if (items.size() == 0) {
        CXTPPropertyGridUpdateContext context;
        BeginUpdate(context);
        rebuild(&RBX::Reflection::ClassDescriptor::rootDescriptor());
        EndUpdate(context);
    }
    std::vector<Item*> all;
    std::set<Item*> pending;
    {
        boost::recursive_mutex::scoped_lock lock(mutex);
        if (dirty) {
            all = items;
            dirty = false;
        } else {
            pending = pendingItems;
            pendingItems.clear();
        }
        posted = false;
    }
    {
        RBX::DataModel::Lock lock(dataModel);
        std::for_each(all.begin(), all.end(), std::bind2nd(std::mem_fun(&Item::update), &groups));
        std::for_each(pending.begin(), pending.end(), std::bind2nd(std::mem_fun(&Item::update), &groups));
    }
    for (int i = 0; i < GetCategories()->GetCount(); ++i) {
        CXTPPropertyGridItem* category = GetCategories()->GetAt(i);
        CXTPPropertyGridItems* children = category->GetChilds();
        bool hidden = true;
        for (int j = 0; j < children->GetCount(); ++j) {
            if (!children->GetAt(j)->IsHidden()) {
                hidden = false;
                break;
            }
        }
        category->SetHidden(hidden);
    }
    RedrawControl();
    return 0;
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class CArray<CXTPPropertyGridItem *,CXTPPropertyGridItem *>;
template class CMap<unsigned int,unsigned int,int,int &>;
template class std::_Container_base_aux_alloc_real<std::allocator<CPropGrid::Item *> >;
template class std::_Tree<std::_Tset_traits<CPropGrid::Item *,std::less<CPropGrid::Item *>,std::allocator<CPropGrid::Item *>,0> >;
template class std::_Vector_const_iterator<CPropGrid::Item *,std::allocator<CPropGrid::Item *> >;
template class std::_Vector_iterator<CPropGrid::Item *,std::allocator<CPropGrid::Item *> >;
template class std::allocator<std::_Tree_nod<std::_Tset_traits<CPropGrid::Item *,std::less<CPropGrid::Item *>,std::allocator<CPropGrid::Item *>,0> >::_Node *>;
template class std::vector<CPropGrid::Item *,std::allocator<CPropGrid::Item *> >;
