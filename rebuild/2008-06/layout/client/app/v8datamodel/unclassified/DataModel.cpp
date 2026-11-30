// 2008-06 native DataModel::onChildAdded 00575750 and DataModel::onEvent(RunService, RunTransition) 00575840 (inactive).
// Same logic as the 2007 donor DataModel.cpp:82/96 (read for evidence): a NetworkClient child locks play mode and nulls the
// workspace mouse command; run-state transitions drive the workspace (RS_RUNNING -> start, RS_PAUSED -> stop, back to
// RS_NORMAL from running -> reset). The 2008 onEvent first tests the flag at +0x259 (renderEnabled) and has no TimeState.
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "util/RunStateOwner.h"

namespace RBX
{
	void DataModel::onChildAdded(Instance* child)
	{
		ServiceProvider::onChildAdded(child);

		if (child->getClassName() == "NetworkClient")
		{
			Verb* lockPlayMode = getVerb("LockPlayMode");
			if (lockPlayMode)
				lockPlayMode->doIt(NULL);

			workspace->setNullMouseCommand();
		}
	}

	void DataModel::onEvent(const RunService* source, RunTransition event)
	{
		if (!renderEnabled)
			return;

		switch (event.newState)
		{
		case RS_NORMAL:
			if (event.oldState == RS_RUNNING)
				workspace->reset();
			break;
		case RS_RUNNING:
			workspace->start();
			break;
		case RS_PAUSED:
			workspace->stop();
			break;
		}
	}
}

#include "v8tree/PropertyChanged.h"

namespace RBX {
void DataModel::onChildChanged(Instance* instance, const PropertyChanged& event)
{
    Instance::onChildChanged(instance, event);
    setDirty(true);
    Instance::event_itemChanged.fire(this, shared_from(instance), &event.getProperty().getDescriptor());
}
}

// DataModel vtable 008303cc slots 5 / 6 (vtable-slot-base over ??_7ServiceProvider slots 5 / 6, onDescendentAdded
// 005726a0 / onDescendentRemoving 005726c0): each calls the ServiceProvider override, then setDirty(true) through the
// IDataState subobject at +0x1f0 (virtual slot 0, tail call). Both overrides are now declared in the core headers
// v8tree/Service.h (ServiceProvider) and v8datamodel/DataModel.h (DataModel), so the former
// DATAMODEL_HEADER_DECLARES_DESCENDENT_HOOKS guard is dropped.
namespace RBX {
// 0057b040
void DataModel::onDescendentAdded(Instance* instance)
{
    ServiceProvider::onDescendentAdded(instance);
    setDirty(true);
}

// 0057b070
void DataModel::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
{
    ServiceProvider::onDescendentRemoving(instance);
    setDirty(true);
}
}
