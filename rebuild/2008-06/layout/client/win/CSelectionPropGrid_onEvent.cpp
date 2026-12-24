// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CSelectionPropGrid.h"
#include "v8datamodel/SelectionChanged.h"
#include "v8datamodel/Selection.h"
#include <algorithm>
#include <boost/bind.hpp>

IMPLEMENT_DYNAMIC(CSelectionPropGrid, CPropGrid)

CSelectionPropGrid::~CSelectionPropGrid()
{
	setSelection(NULL);
}

void CSelectionPropGrid::onEvent(const RBX::Selection*, RBX::SelectionChanged change)
{
	boost::shared_ptr<RBX::Instance>* p = reinterpret_cast<boost::shared_ptr<RBX::Instance>*>(&change);
	if (p[0])
		addInstance(p[0]);
	if (p[1])
		removeInstance(p[1]);
	boost::recursive_mutex::scoped_lock lock(mutex);
	dirty = true;
	pendingItems.clear();
	requestUpdate();
}

void CSelectionPropGrid::setSelection(RBX::Selection* value)
{
	boost::recursive_mutex::scoped_lock lock(mutex);
	if (selection)
	{
		RBX::Notifier<RBX::Selection, RBX::SelectionChanged>::disconnect(selection, this);
		std::for_each(selection->selection->begin(), selection->selection->end(),
		    boost::bind(&CPropGrid::removeInstance, this, _1));
	}
	pendingItems.clear();
	groups.clear();
	selection = RBX::shared_from(value);
	if (selection)
	{
		std::for_each(
		    selection->selection->begin(), selection->selection->end(), boost::bind(&CPropGrid::addInstance, this, _1));
		RBX::Notifier<RBX::Selection, RBX::SelectionChanged>::connect(selection, this);
	}
	dirty = true;
	requestUpdate();
}

template class boost::_bi::value<CSelectionPropGrid*>;
template class boost::_mfi::mf1<void, CPropGrid, boost::shared_ptr<RBX::Instance> >;
template class std::_Vector_const_iterator<RBX::Listener<RBX::Selection, RBX::SelectionChanged>*,
    std::allocator<RBX::Listener<RBX::Selection, RBX::SelectionChanged>*> >;
template class std::_Vector_iterator<RBX::Listener<RBX::Selection, RBX::SelectionChanged>*,
    std::allocator<RBX::Listener<RBX::Selection, RBX::SelectionChanged>*> >;
template class std::vector<RBX::Listener<RBX::Selection, RBX::SelectionChanged>*,
    std::allocator<RBX::Listener<RBX::Selection, RBX::SelectionChanged>*> >;
