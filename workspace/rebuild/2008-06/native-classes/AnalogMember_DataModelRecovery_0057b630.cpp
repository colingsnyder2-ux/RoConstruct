// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// dla 2026-12-13 (inactive): Source of the DataModelRecovery_0057b630.obj member of pre5962_pre5872_analog_nodz.lib: only DataModel::onChildChanged, onDescendentRemoving, and onDescendentAdded, the rows the link takes from it. Bodies: DataModelRecovery_0057b630.cpp history (9984e8b25d^) and its 0057b070 note; byte-identical to the member.
#include "v8datamodel/DataModel.h"
#include "v8tree/PropertyChanged.h"

namespace RBX {
void DataModel::onChildChanged(Instance* instance, const PropertyChanged& event)
{
    Instance::onChildChanged(instance, event);
    setDirty(true);
    Instance::event_itemChanged.fire(this, shared_from(instance), &event.getProperty().getDescriptor());
}

// 0057b040 (n63+: V8datamodelMiscE no longer defines it; this member is the provider)
void DataModel::onDescendentAdded(Instance* instance)
{
    ServiceProvider::onDescendentAdded(instance);
    setDirty(true);
}

void DataModel::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
{
    ServiceProvider::onDescendentRemoving(instance);
    setDirty(true);
}
}
