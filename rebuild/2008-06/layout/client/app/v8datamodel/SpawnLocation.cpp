// =============================================================================
// SpawnLocation.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/SpawnLocation.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Flags (lf10): /I{headers}/part-embedded gives PartInstance its 2008 non-virtual size 0x3e8, so teamColor sits at
// +0x3e8 as getTeamColor 005d1ba0 / setTeamColor 005d37b0 read it (default include path compiled +0x2d0).
// 2008-06 native RBX::SpawnLocation and RBX::SpawnerService (inactive): one original unit (005d1ba0..005d39f0,
// initializers 007f5f20..007f5fb0, atexit 007feff0..007ff070). Evidence in native-headers/v8datamodel/
// SpawnLocation.h and SpawnerService.h. Verified by tests/record_native_spawn.py.
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/DebrisService.h"
#include "Network/Player.h"
#include <stdexcept>
#include <vector>
#include <stdlib.h>

namespace RBX
{
	char sSpawnLocation[] = "SpawnLocation";         // 009525cc (doDeclare 00489e60)
	const char sSpawnerService[] = "SpawnerService"; // 0083ba38 (doDeclare 00489ed0)

	// Template members the shared headers only declare (same definitions as Team.cpp / DecalBases.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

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

	// 005d2b80 (1084 bytes, ret 0xc; moved from SpawnerServiceSpawnPlayer.cpp in batch 27: getTeamColor 005d1ba0 is
	// defined above in this original unit, so it is inlined as in the target; /fp:fast keeps y + 7 in a register).
	// Identity: string 0083bda0 "SpawnPlayer couldn't get the workspace"; donor
	// tools/openrbx Client/App/v8datamodel/SpawnLocation.cpp SpawnerService::SpawnPlayer; caller
	// Player::loadCharacter 004957a0. Callees: find<Workspace> 00491e50, RootInstance::moveToPoint 005909e0
	// (Vector3(0, 100 [008163a4], 0)), PartInstance::getCoordinateFrame 00598cb0 (+7 [00831db4] on y),
	// create<ForceField> 005c1520, Instance::setParent 0055a8f0, ServiceProvider::create<DebrisService>(const
	// Instance*) 005d2b30, DebrisService::addItem 0063bbc0 (fild of duration +0x404 to double).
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

	// 005d3490 (448 bytes, ret 4): teamColor +0x3e8 = 0xc2 (BrickColor default), scoped_connection +0x3ec, neutral
	// +0x400, allowTeamChangeOnTouch +0x401, duration +0x404, then PartInstance::setName 00598c20 with a std::string
	// built from the class-name array sSpawnLocation itself (push 0x9525cc), not a separate literal.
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
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::SpawnLocation *> >;
template class std::_List_nod<RBX::SpawnLocation *,std::allocator<RBX::SpawnLocation *> >;
template class std::_List_ptr<RBX::SpawnLocation *,std::allocator<RBX::SpawnLocation *> >;
template class std::_List_val<RBX::SpawnLocation *,std::allocator<RBX::SpawnLocation *> >;
template class std::allocator<std::_List_nod<RBX::SpawnLocation *,std::allocator<RBX::SpawnLocation *> >::_Node *>;
template class std::allocator<std::_List_nod<RBX::SpawnLocation *,std::allocator<RBX::SpawnLocation *> >::_Node>;
template class std::list<RBX::SpawnLocation *,std::allocator<RBX::SpawnLocation *> >;

// Retired staging unit (batch 27). RBX::SpawnerService::SpawnPlayer 005d2b80 now lives in its original unit,
// native-classes/SpawnLocation.cpp (005d1ba0..005d39f0), where SpawnLocation::getTeamColor 005d1ba0 is defined and
// inlined as in the target: byte-exact there (with /fp:fast added to that unit; SpawnLocation.cpp kept every baseline
// exact). Every exact row this unit used to produce is also exact in SpawnLocation.cpp. This file no longer defines
// anything; it can be removed by the owner.

// 2008-06 native RBX::SpawnLocation touch/registration members of the original SpawnLocation unit 005d1ba0..005d39f0
// (the rest is native-classes/SpawnLocation.cpp). Flags copied from SpawnLocation.cpp.
// native-headers/v8datamodel/SpawnLocation.h declares the private slot member onEvent_spawnerTouched (005d1ec0, openrbx
// SpawnLocation.h) since batch 46, so the /I{headers}/spawn-touched overlay is no longer used here (the overlay folder is
// left for its owner to retire). Proposal: move both bodies into SpawnLocation.cpp, their original unit (getTeamColor
// 005d1ba0 is then inlined through the accessor as in the original).
#include "humanoid/Humanoid.h"
#include "Network/Players.h"
#include <boost/bind.hpp>

namespace RBX
{
	// 005d1ec0 (placeholder func_005d1ec0): allowTeamChangeOnTouch +0x401, parent +0x104, Humanoid::modelIsCharacter
	// 005d9a20, Players::getPlayerFromCharacter 0049acd0, Player::setTeamColor 00494600 with teamColor +0x3e8 read
	// directly (INFERRED: openrbx calls getTeamColor(), which the original unit inlines; it is out of line here),
	// Player::setNeutral 00494620 (neutral +0x400). openrbx SpawnLocation::onEvent_spawnerTouched.
	// NEAR MISS (190 B vs 222 B): identical instruction stream except that the original keeps a separate partial copy
	// of the shared_ptr parameter release on the early-return path (laid out first, tail-merged at its lock xadd) where
	// this build merges both exits. Rejected (batch 42): early return + combined test; nested if with a named Humanoid*;
	// positive if wrapping the body with an inner return. Parked.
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

	// 005d37d0 (placeholder func_005d37d0, vtable slot 12): the 2008 body makes no base onServiceProvider call.
	// event_Touched 00976164 connect 004a3340 (third argument 10), slot ctor 005d2a60, scoped_connection assign
	// 00595540; create<SpawnerService>() 005d33a0 with RegisterSpawner (list push_back) inlined; find<SpawnerService>()
	// 00490c30 with UnregisterSpawner (list remove 0062c0c0) inlined.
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
