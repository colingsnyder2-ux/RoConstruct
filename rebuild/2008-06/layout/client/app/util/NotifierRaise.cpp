// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Instance.h"
#include "v8tree/PropertyChanged.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/ToolsPart.h"
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/Events.h"
#include "v8world/World.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/Workspace.h"
#include "AppUnit558_2008/InstanceDescendantRemoving2008.h"
#include "v8xml/XmlElement.h"
#include "v8datamodel/MergeBinder2008.h" // IReferenceBinder (announceID slot 0)
#include <boost/bind.hpp>

namespace RBX
{
	inline CanAggregateChanged::CanAggregateChanged(const CanAggregateChanged& other) : canClump(other.canClump) {}

	template void Notifier<Instance, PropertyChanged>::raise(
	    PropertyChanged, Listener<Instance, PropertyChanged>*) const;
	template void Notifier<Instance, PropertyChanged>::raise(PropertyChanged) const throw();
	template void Notifier<PartInstance, CanAggregateChanged>::raise(CanAggregateChanged) const throw();
	template void Notifier<Selection, SelectionChanged>::raise(
	    SelectionChanged, Listener<Selection, SelectionChanged>*) const;
}

template void RBX::Notifier<RBX::World, RBX::AutoJoin>::raise(
    RBX::AutoJoin, RBX::Listener<RBX::World, RBX::AutoJoin>*) const;

template void RBX::Notifier<RBX::RunService, RBX::RunState>::raise(
    RBX::RunState, RBX::Listener<RBX::RunService, RBX::RunState>*) const;

template void RBX::Notifier<RBX::Workspace, RBX::DrawChanged>::raise(
    RBX::DrawChanged, RBX::Listener<RBX::Workspace, RBX::DrawChanged>*) const;

template void RBX::Notifier<RBX::Instance, RBX::AncestorChanged>::raise(
    RBX::AncestorChanged, RBX::Listener<RBX::Instance, RBX::AncestorChanged>*) const;

template void RBX::Notifier<RBX::RunService, RBX::RunTransition>::raise(
    RBX::RunTransition, RBX::Listener<RBX::RunService, RBX::RunTransition>*) const;

template void RBX::Notifier<RBX::Instance, RBX::DescendantAdded>::raise(
    RBX::DescendantAdded, RBX::Listener<RBX::Instance, RBX::DescendantAdded>*) const;
