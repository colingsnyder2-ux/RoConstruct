// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Teams.h"
#include "script/ScriptContext.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/PhysicsService.h"

namespace RBX
{
	const char sServiceProvider[] = "ServiceProvider"; // 0082f7d8

// INFERRED: function-local static of ServiceProvider::newIndex() result; guard bit 0 at 0x97145c, value at 0x971458.

	void ServiceProvider::onDescendentAdded(Instance* instance)
	{
		Instance::onDescendentAdded(instance);
		instance->onServiceProvider(NULL, this);
	}

	void ServiceProvider::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		instance->onServiceProvider(this, NULL);
		Instance::onDescendentRemoving(instance);
	}

	boost::shared_ptr<Instance> ServiceProvider::createChild(const Name& className) // 00572e40
	{
		boost::shared_ptr<Instance> instance = findServiceByClassName(className);
		if (instance)
			return instance;
		return AbstractFactoryProduct<Instance>::create(className);
	}

	size_t ServiceProvider::newIndex()
	{
		static size_t index = 0xffffffff;
		return InterlockedIncrement(reinterpret_cast<LONG*>(&index));
	}
}
