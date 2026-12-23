// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
namespace RBX { typedef DescendantAdded DescendentAdded; typedef DescendantRemoving DescendentRemoving; }
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/JointsService.h"
#include "gui/Gui.h"
#include "util/RunStateOwner.h"
#include "util/Sound.h"
#include <boost/thread/once.hpp>
#include "util/UIEvent2008.h"

namespace RBX
{
class PhysicsService;
template<> PhysicsService* ServiceProvider::create<PhysicsService>() const;

template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
template<class Class> size_t ServiceProvider::getClassIndex()
{
    static boost::once_flag flag = BOOST_ONCE_INIT;
    boost::call_once(&callDoGetClassIndex<Class>, flag);
    return doGetClassIndex<Class>();
}

template<class Class> Class* ServiceProvider::find() const
{
    size_t index = getClassIndex<Class>();
    Class* service;
    if (index + 1 > serviceArray.size())
    {
        serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
        service = NULL;
    }
    else
    {
        service = static_cast<Class*>(serviceArray[index].get());
        if (service != NULL)
            return service;
    }
    boost::shared_ptr<Instance> item = findServiceByClassName(Class::className());
    if (!item)
        return NULL;
    service = static_cast<Class*>(item.get());
    serviceArray[index] = item;
    return service;
}

template<class Class> Class* ServiceProvider::create() const
{
    Class* service = find<Class>();
    if (service == NULL)
    {
        boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
        service = value.get();
        size_t index = getClassIndex<Class>();
        serviceArray[index] = value;
        service->setParent(const_cast<ServiceProvider*>(this));
    }
    return service;
}

template StarterPackService* ServiceProvider::create<StarterPackService>() const;   // 004b3960

void DataModel::initializeContents(bool start) {
    workspace->setParent(this);
    guiRoot->setParent(this);
    guiHooks->setParent(this);
    localBackpack = shared_from(ServiceProvider::create<LocalBackpack>());
    starterPackService = shared_from(ServiceProvider::create<StarterPackService>());
    runService = shared_from(ServiceProvider::create<RunService>());
    ServiceProvider::create<Soundscape::SoundService>();
    workspace->setDefaultMouseCommand();
    workspace->setVerbParent(this);
    if (start) runService->start();
    Notifier<RunService, RunTransition>::connect(runService, this);
    ServiceProvider::create<JointsService>();
    ServiceProvider::create<PhysicsService>();
}
}

namespace RBX
{
	void DataModel::func_00577460(const UIEvent& event)
	{
		if (renderEnabled)
		{
			if (event.eventType != UIEvent::NO_EVENT)
				processEvent(event);
			switch (runService->getRunState())   // INFERRED: switch form gives the mov/sub 1/je shape
			{
				case RS_RUNNING:
				break;
				default:
				workspace->raise(DrawChanged());
			}
		}
	}
}
