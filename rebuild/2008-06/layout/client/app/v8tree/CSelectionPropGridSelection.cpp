// =============================================================================
// CSelectionPropGridSelection.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/CSelectionPropGridSelection.cpp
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

#include "CSelectionPropGrid.h"
#include "v8datamodel/Selection.h"
#include <algorithm>
#include <boost/bind.hpp>

void CSelectionPropGrid::setSelection(RBX::Selection* value)
{
    boost::recursive_mutex::scoped_lock lock(mutex);
    if (selection) {
        RBX::Notifier<RBX::Selection, RBX::SelectionChanged>::disconnect(selection, this);
        std::for_each(selection->selection->begin(), selection->selection->end(),
                      boost::bind(&CPropGrid::removeInstance, this, _1));
    }
    pendingItems.clear();
    groups.clear();
    selection = RBX::shared_from(value);
    if (selection) {
        std::for_each(selection->selection->begin(), selection->selection->end(),
                      boost::bind(&CPropGrid::addInstance, this, _1));
        RBX::Notifier<RBX::Selection, RBX::SelectionChanged>::connect(selection, this);
    }
    dirty = true;
    requestUpdate();
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class boost::_bi::value<CSelectionPropGrid *>;
template class boost::_mfi::mf1<void,CPropGrid,boost::shared_ptr<RBX::Instance> >;
template class std::_Vector_const_iterator<RBX::Listener<RBX::Selection,RBX::SelectionChanged> *,std::allocator<RBX::Listener<RBX::Selection,RBX::SelectionChanged> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::Selection,RBX::SelectionChanged> *,std::allocator<RBX::Listener<RBX::Selection,RBX::SelectionChanged> *> >;
template class std::vector<RBX::Listener<RBX::Selection,RBX::SelectionChanged> *,std::allocator<RBX::Listener<RBX::Selection,RBX::SelectionChanged> *> >;
