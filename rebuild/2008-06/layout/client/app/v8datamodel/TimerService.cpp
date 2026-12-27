// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/TimerService.h"
#include "humanoid/Humanoid2008.h"
#include "reflection/reflection.inl"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/BodyColors.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/UserController.h"
#include "util/Object.inl"

namespace RBX
{
	char sTimerService[] = "Timer"; // 00953654: the 2008 class name is "Timer" (doDeclare 0048a250)

	TimerService::TimerService() {}

	void TimerService::delay(boost::function0<void> func, double seconds)
	{
		Item item;
		item.time = G3D::System::getLocalTime() + seconds;
		item.func = func;

		// 005d6e10 walks forward and inserts before the first later item, else appends.
		for (std::list<Item>::iterator iter = items.begin(); iter != items.end(); ++iter)
		{
			if (iter->time > item.time)
			{
				items.insert(iter, item);
				goto done; // one shared exit: a plain return duplicates the Item destructor
			}
		}

		items.push_back(item);
	done:;
	}

	void TimerService::onEvent(const RunService* source, Heartbeat event)
	{
		double time = G3D::System::getLocalTime();

		while (items.size() > 0)
		{
			Item& item = items.front();

			if (time >= item.time)
			{
				try
				{
					item.func();
				}
				catch (std::exception& e)
				{
					StandardOut::singleton()->print(MESSAGE_WARNING, e);
				}

				items.pop_front();
			}
			else
			{
				break;
			}
		}
	}

	void TimerService::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		Notifier<RunService, Heartbeat>::disconnect(runService, this);
		runService = shared_from(ServiceProvider::create<RunService>(newProvider));
		Notifier<RunService, Heartbeat>::connect(runService, this);
	}
}

template class std::_Container_base_aux_alloc_real<std::allocator<RBX::TimerService::Item> >;
template class std::allocator<RBX::TimerService::Item>;
template class std::allocator<
    std::_List_nod<RBX::TimerService::Item, std::allocator<RBX::TimerService::Item> >::_Node*>;
template void RBX::Name::callDoDeclare<RBX::sTimerService>();
template boost::shared_ptr<RBX::Humanoid> RBX::Creatable<RBX::Instance>::create<RBX::Humanoid>();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Humanoid, RBX::Instance,
    RBX::sHumanoid>::Creator::create() const;
template class boost::shared_ptr<RBX::Humanoid>;

#pragma float_control(precise, on, push)

template boost::shared_ptr<RBX::HopperBin> RBX::Creatable<RBX::Instance>::create<RBX::HopperBin>();
template boost::shared_ptr<RBX::StarterPackService> RBX::Creatable<RBX::Instance>::create<RBX::StarterPackService>();
template boost::shared_ptr<RBX::LegacyHopperService> RBX::Creatable<RBX::Instance>::create<RBX::LegacyHopperService>();
template boost::shared_ptr<RBX::SpawnLocation> RBX::Creatable<RBX::Instance>::create<RBX::SpawnLocation>();
template boost::shared_ptr<RBX::SpawnerService> RBX::Creatable<RBX::Instance>::create<RBX::SpawnerService>();
template boost::shared_ptr<RBX::ShirtGraphic> RBX::Creatable<RBX::Instance>::create<RBX::ShirtGraphic>();
template boost::shared_ptr<RBX::Clothing> RBX::Creatable<RBX::Instance>::create<RBX::Clothing>();
template boost::shared_ptr<RBX::BodyColors> RBX::Creatable<RBX::Instance>::create<RBX::BodyColors>();
template boost::shared_ptr<RBX::Skin> RBX::Creatable<RBX::Instance>::create<RBX::Skin>();
template boost::shared_ptr<RBX::Teams> RBX::Creatable<RBX::Instance>::create<RBX::Teams>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::HopperBin, RBX::BackpackItem,
    RBX::sHopperBin>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::StarterPackService, RBX::Hopper,
    RBX::sStarterPackService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::LegacyHopperService, RBX::Hopper,
    RBX::sLegacyHopperService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Backpack, RBX::Hopper,
    RBX::sBackpack>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::SpawnLocation, RBX::PartInstance,
    RBX::sSpawnLocation>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::SpawnerService, RBX::Instance,
    RBX::sSpawnerService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ShirtGraphic, RBX::CharacterAppearance,
    RBX::sShirtGraphic>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Clothing, RBX::CharacterAppearance,
    RBX::sClothing>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Pants, RBX::Clothing, RBX::sPants>::Creator::create()
    const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Shirt, RBX::Clothing, RBX::sShirt>::Creator::create()
    const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyColors, RBX::CharacterAppearance,
    RBX::sBodyColors>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Skin, RBX::CharacterAppearance,
    RBX::sSkin>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Teams, RBX::Instance, RBX::sTeams>::Creator::create()
    const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::TimerService, RBX::Instance,
    RBX::sTimerService>::Creator::create() const;

template class boost::shared_ptr<RBX::BodyColors>;
template class boost::shared_ptr<RBX::Clothing>;
template class boost::shared_ptr<RBX::HopperBin>;
template class boost::shared_ptr<RBX::LegacyHopperService>;
template class boost::shared_ptr<RBX::Pants>;
template class boost::shared_ptr<RBX::Shirt>;
template class boost::shared_ptr<RBX::ShirtGraphic>;
template class boost::shared_ptr<RBX::Skin>;
template class boost::shared_ptr<RBX::SpawnLocation>;
template class boost::shared_ptr<RBX::SpawnerService>;
template class boost::shared_ptr<RBX::StarterPackService>;
template class boost::shared_ptr<RBX::Teams>;

template void RBX::Name::callDoDeclare<RBX::sFlagStand>();

template void RBX::Name::callDoDeclare<RBX::sFlagStandService>();

// 0048e810

template void RBX::Name::callDoDeclare<RBX::sJointInstance>();

template void RBX::Name::callDoDeclare<RBX::sJointInstance>();

// 005d8740

template class RBX::FilteredSelection<class RBX::PartInstance>;

// 005d88d0
template class RBX::FilteredSelection<class RBX::PartInstance>;

// 0045b820: ServiceProvider::callDoGetClassIndex<RBX::ControllerService>, a 5-byte jump to 0045b2b0. The functions that pass this thunk to call_once then declare the class name "ControllerService", the name of RBX::ControllerService

template void RBX::ServiceProvider::callDoGetClassIndex<RBX::ControllerService>();

// 004969f0: ServiceProvider::callDoGetClassIndex<RBX::Teams>, a 5-byte jump to 004962f0. The functions that pass this thunk to call_once then declare the class name "Teams", the name of RBX::Teams
template void RBX::ServiceProvider::callDoGetClassIndex<RBX::Teams>();
#pragma float_control(pop)
