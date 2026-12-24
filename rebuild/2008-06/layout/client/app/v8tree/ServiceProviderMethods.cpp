// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Service.h"
#include "v8datamodel/Teams.h"
#include "script/ScriptContext.h"
#include "v8datamodel/UserController.h"
#include "util/ContentProvider.h"
#include "v8datamodel/GeometryService.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/PhysicsService.h"
#include <string>
#include <windows.h>
#include <shlobj.h>
#include <stdexcept>
#include <stdio.h>

namespace RBX
{
	template<class Class>
	Class* ServiceProvider::find(const Instance* context)
	{
		for (const Instance* instance = context; instance != NULL; instance = instance->getParent())
		{
			const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance);
			if (provider != NULL)
				return provider->find<Class>();
		}
		return NULL;
	}

	template<class Class>
	Class* ServiceProvider::create(const Instance* context)
	{
		for (const Instance* instance = context; instance != NULL; instance = instance->getParent())
		{
			const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance);
			if (provider != NULL)
				return provider->create<Class>();
		}
		return NULL;
	}

	template Teams* ServiceProvider::find<Teams>(const Instance*);                         // 0049ab50
	template ScriptContext* ServiceProvider::find<ScriptContext>(const Instance*);         // 00586910
	template ControllerService* ServiceProvider::find<ControllerService>(const Instance*); // 005a32e0
	template ContentProvider* ServiceProvider::find<ContentProvider>(const Instance*);
	template GeometryService* ServiceProvider::find<GeometryService>(const Instance*);
	template RunService* ServiceProvider::find<RunService>(const Instance*);
	template Visit* ServiceProvider::find<Visit>(const Instance*);

	template ContentProvider* ServiceProvider::create<ContentProvider>(const Instance*); // 00465210
	template ControllerService* ServiceProvider::create<ControllerService>(const Instance*);
	template FlagStandService* ServiceProvider::create<FlagStandService>(const Instance*);
	template PhysicsService* ServiceProvider::create<PhysicsService>(const Instance*);
}

// INFERRED: function-local static of ServiceProvider::newIndex() result; guard bit 0 at 0x97145c, value at 0x971458.

extern "C" unsigned int fn_004ab470()
{
	static unsigned int value = (unsigned int)RBX::ServiceProvider::newIndex();
	return value;
}

// ---- merged from ServiceProvider_newIndex.cpp ----
// INFERRED: hidden return slot in [esp+0x120] is a std::string NRVO result; arg 2 is the CSIDL.
extern "C" std::string fn_0045af20(int csidl)
{
	std::string result;
	LPITEMIDLIST pidl;
	char path[MAX_PATH];
	if (SUCCEEDED(SHGetSpecialFolderLocation(0, csidl, &pidl)) && SHGetPathFromIDListA(pidl, path))
		result = path;
	return result;
}

// INFERRED: function-local static initialized from ServiceProvider::newIndex()
// (the SEH frame and the guard bit in the disassembly come from the static init)
extern "C" unsigned int fn_0045b2b0()
{
	static unsigned int value = RBX::ServiceProvider::newIndex();
	return value;
}

namespace RBX
{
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

	struct ServiceEventLocal
	{
		boost::shared_ptr<Instance> service;
	};

	boost::shared_ptr<Instance> ServiceProvider::createChild(const Name& className) // 00572e40
	{
		boost::shared_ptr<Instance> instance = findServiceByClassName(className);
		if (instance)
			return instance;
		return AbstractFactoryProduct<Instance>::create(className);
	}

	size_t ServiceProvider::newIndex() // ServiceLookup.cpp
	{
		static size_t index = 0xffffffff;
		return InterlockedIncrement(reinterpret_cast<LONG*>(&index));
	}
}
