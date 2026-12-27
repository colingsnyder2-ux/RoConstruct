// ServiceFind.cpp
// Template lookup of a service by class index, with caching.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/ChangeHistoryService.h"
#include "util/Sound.h"
#include "v8datamodel/Visit.h"
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "Network/Players.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/PhysicsService.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/JointsService.h"
#include "v8datamodel/Lighting2008.h"
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Workspace.h"

// INFERRED: one home for the lookups; this unit calls shared_ptr's destructor out of line, as every shipped copy does.
namespace RBX
{
	// Returns the service of a type from the index cache, searching and caching it if needed.
	template<class Class>
	Class* ServiceProvider::find() const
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
		if (Class::isNullClassName())
			return NULL;
		boost::shared_ptr<Instance> item = findServiceByClassName(Class::className());
		if (!item)
			return NULL;
		service = static_cast<Class*>(item.get());
		serviceArray[index] = item;
		return service;
	}

	template ChangeHistoryService* ServiceProvider::find<ChangeHistoryService>() const;
	template Network::Client* ServiceProvider::find<Network::Client>() const;
	template ContentProvider* ServiceProvider::find<ContentProvider>() const;
	template ControllerService* ServiceProvider::find<ControllerService>() const;
	template DebrisService* ServiceProvider::find<DebrisService>() const;
	template FlagStandService* ServiceProvider::find<FlagStandService>() const;
	template GeometryService* ServiceProvider::find<GeometryService>() const;
	template JointsService* ServiceProvider::find<JointsService>() const;
	template Lighting* ServiceProvider::find<Lighting>() const;
	template LocalBackpack* ServiceProvider::find<LocalBackpack>() const;
	template PhysicsService* ServiceProvider::find<PhysicsService>() const;
	template Network::Players* ServiceProvider::find<Network::Players>() const;
	template RunService* ServiceProvider::find<RunService>() const;
	template ScriptContext* ServiceProvider::find<ScriptContext>() const;
	template Selection* ServiceProvider::find<Selection>() const;
	template Network::Server* ServiceProvider::find<Network::Server>() const;
	template Soundscape::SoundService* ServiceProvider::find<Soundscape::SoundService>() const;
	template SpawnerService* ServiceProvider::find<SpawnerService>() const;
	template StarterPackService* ServiceProvider::find<StarterPackService>() const;
	template Stats::StatsService* ServiceProvider::find<Stats::StatsService>() const;
	template Teams* ServiceProvider::find<Teams>() const;
	template TimerService* ServiceProvider::find<TimerService>() const;
	template Visit* ServiceProvider::find<Visit>() const;
	template Workspace* ServiceProvider::find<Workspace>() const;
	template FilteredSelection<Instance>* ServiceProvider::find<FilteredSelection<Instance>>() const;
	template FilteredSelection<ModelInstance>* ServiceProvider::find<FilteredSelection<ModelInstance>>() const;
	template FilteredSelection<PVInstance>* ServiceProvider::find<FilteredSelection<PVInstance>>() const;
	template FilteredSelection<PartInstance>* ServiceProvider::find<FilteredSelection<PartInstance>>() const;
}
