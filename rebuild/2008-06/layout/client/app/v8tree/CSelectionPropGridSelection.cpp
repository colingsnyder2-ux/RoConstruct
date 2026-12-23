// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
