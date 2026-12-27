// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/DebrisService.h"
#include "humanoid/Humanoid2008.h"
#include "Network/Players.h"
#include "reflection/reflection.inl"

namespace RBX
{
	char sSpawnLocation[] = "SpawnLocation";         // 009525cc (doDeclare 00489e60)
	const char sSpawnerService[] = "SpawnerService"; // 0083ba38 (doDeclare 00489ed0)

	// Dynamic initializers 007f5f20, 007f5f50, 007f5f80, 007f5fb0 (in this order).
	Reflection::BoundProp<int, 1> SpawnLocation::prop_Duration("Duration", "Forcefield", &SpawnLocation::duration, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<bool, 1> SpawnLocation::prop_Neutral("Neutral", "Teams", &SpawnLocation::neutral, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<bool, 1> SpawnLocation::prop_AllowTeamChangeOnTouch("AllowTeamChangeOnTouch", "Teams", &SpawnLocation::allowTeamChangeOnTouch, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<SpawnLocation, BrickColor> prop_TeamColor("TeamColor", "Teams", &SpawnLocation::getTeamColor, &SpawnLocation::setTeamColor, Reflection::PropertyDescriptor::STANDARD);

	BrickColor SpawnLocation::getTeamColor() const
	{
		return teamColor;
	}

	SpawnerService::~SpawnerService()
	{
	}

	// 005d2b80
	void SpawnerService::SpawnPlayer(boost::shared_ptr<ModelInstance> model, Network::Player* p)
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (!workspace)
			throw std::runtime_error("SpawnPlayer couldn't get the workspace");

		if (spawners.size() == 0)
		{
			workspace->moveToPoint(model.get(), G3D::Vector3(0.0f, 100.0f, 0.0f));
			return;
		}

		std::vector<SpawnLocation*> possibleLocations;

		std::list<SpawnLocation*>::iterator it;
		for (it = spawners.begin(); it != spawners.end(); ++it)
		{
			if ((*it)->neutral)
				possibleLocations.push_back(*it);
			else if (!p->getNeutral() && p->getTeamColor() == (*it)->getTeamColor())
				possibleLocations.push_back(*it);
		}

		if (possibleLocations.size() == 0)
		{
			workspace->moveToPoint(model.get(), G3D::Vector3(0.0f, 100.0f, 0.0f));
			return;
		}

		SpawnLocation* location = possibleLocations[rand() % possibleLocations.size()];

		G3D::Vector3 dropPoint = location->getCoordinateFrame().translation;
		dropPoint.y += 7.0f;

		int duration = location->duration;
		if (duration > 0)
		{
			boost::shared_ptr<ForceField> f = Creatable<Instance>::create<ForceField>();
			f->setParent(model.get());
			DebrisService* debris = ServiceProvider::create<DebrisService>(this);
			debris->addItem(f, location->duration);
		}

		workspace->moveToPoint(model.get(), dropPoint);
	}

	// 005d30c0: Instance::propArchivable (BoundProp<bool,1> 00973e74, initializer 007f28e0) set through the 2008
	// TypedPropertyDescriptor::GetSet setValue (slot 3, +0xc). The ctor instantiates DescribedCreatable<SpawnerService,
	// Instance, sSpawnerService>() (005d2fc0, 005d1d10) implicitly.
	SpawnerService::SpawnerService()
	{
		setName("SpawnerService");
		Instance::propArchivable.setValue(this, false);
	}

	// 005d3490
	SpawnLocation::SpawnLocation()
		: neutral(true),
		  allowTeamChangeOnTouch(false),
		  duration(10)
	{
		setName(sSpawnLocation);
	}

	void SpawnLocation::setTeamColor(BrickColor color)
	{
		teamColor = color;
		raisePropertyChanged(prop_TeamColor);
	}

	// 005d1ec0 directly. INFERRED: calls getTeamColor, which the original inlines.
	// NEAR MISS (190 B vs 222 B): the original keeps a separate copy of the shared_ptr release on the early-return path; this build merges both exits.
	// Rejected: early return + combined test; nested if with a named Humanoid*; positive if with inner return. Parked.
	void SpawnLocation::onEvent_spawnerTouched(boost::shared_ptr<Instance> other)
	{
		if (!allowTeamChangeOnTouch)
			return;

		Instance* character = other->getParent();
		if (character && Humanoid::modelIsCharacter(character))
		{
			Network::Player* player = Network::Players::getPlayerFromCharacter(character);
			if (player)
			{
				player->setTeamColor(teamColor);
				player->setNeutral(neutral);
			}
		}
	}

	// 005d37d0
	void SpawnLocation::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider == NULL)
		{
			spawnerTouched = PartInstance::event_Touched.connect(this, boost::bind(&SpawnLocation::onEvent_spawnerTouched, this, _1), 10);

			SpawnerService* spawnerService = newProvider ? newProvider->create<SpawnerService>() : NULL;
			spawnerService->RegisterSpawner(this);
		}

		if (newProvider == NULL)
		{
			spawnerTouched.disconnect();

			SpawnerService* spawnerService = oldProvider ? oldProvider->find<SpawnerService>() : NULL;
			spawnerService->UnregisterSpawner(this);
		}
	}
}

template class std::_Container_base_aux_alloc_real<std::allocator<RBX::SpawnLocation *> >;
template class std::_List_nod<RBX::SpawnLocation *,std::allocator<RBX::SpawnLocation *> >;
template class std::_List_ptr<RBX::SpawnLocation *,std::allocator<RBX::SpawnLocation *> >;
template class std::_List_val<RBX::SpawnLocation *,std::allocator<RBX::SpawnLocation *> >;
template class std::allocator<std::_List_nod<RBX::SpawnLocation *,std::allocator<RBX::SpawnLocation *> >::_Node *>;
template class std::allocator<std::_List_nod<RBX::SpawnLocation *,std::allocator<RBX::SpawnLocation *> >::_Node>;
template class std::list<RBX::SpawnLocation *,std::allocator<RBX::SpawnLocation *> >;

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::SpawnLocation, RBX::PartInstance, RBX::sSpawnLocation>::Creator::create() const;
