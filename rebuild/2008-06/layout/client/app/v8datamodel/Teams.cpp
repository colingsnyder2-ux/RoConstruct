// Teams.cpp
// Teams service, FlagStand/FlagStandService, SpawnLocation/SpawnerService, and Seat.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/PartChunk.h"
#include "RenderLib/ViewBase.h"
#include "script/ScriptContext.h"
#include "util/Sound.h"
#include "AppDraw/DrawAdorn.h"
#include "RenderLib/TextureProxy.h"
#include "v8tree/ServiceFind.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/Sky.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/DebrisService.h"
#include "humanoid/Humanoid.h"
#include "Network/Players.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/Seat.h"
#include "v8world/Assembly.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Feature.h"
#include "AppDraw/Draw.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/GameSettings.h"
#include "reflection/Metadata.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Backpack.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/ScriptMouseCommand.h"
#include "StandardVerbs.h"
#include "tool/DecalTool.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/DataModel.h"

namespace RBX
{
	namespace Soundscape { class SoundId; }
	namespace Reflection
	{
		template<> inline const Type& Type::singleton<TextureId>() { return Type::singleton<ContentId>(); }
		template<> inline const Type& Type::singleton<Soundscape::SoundId>() { return Type::singleton<ContentId>(); }
	}

	// Picks an empty stand of the flag's team colour to return the flag to.
	FlagStand* FlagStandService::FindClosestEmptyStandForFlag(Flag* f)
	{
		if (flagStands.empty())
			return NULL;

		std::vector<FlagStand*> possibleLocations;

		for (std::list<FlagStand*>::const_iterator iter = flagStands.begin(); iter != flagStands.end(); ++iter)
		{
			BrickColor standColor = (*iter)->teamColor;
			if (standColor == f->getTeamColor() && !(*iter)->GetFlag())
				possibleLocations.push_back(*iter);
		}

		if (possibleLocations.size() == 0)
			return NULL;

		int index = rand() % possibleLocations.size();

		return possibleLocations[index];
	}

	FlagStandService::~FlagStandService() {}

	FlagStand* FlagStandService::FindStandWithFlag(Flag* f)
	{
		if (flagStands.empty())
			return NULL;
		for (std::list<FlagStand*>::const_iterator iter = flagStands.begin(); iter != flagStands.end(); iter++)
			if ((*iter)->GetFlag() == f)
				return *iter;
		return NULL;
	}

	const char sFlagStandService[] = "FlagStandService";

	FlagStandService::FlagStandService()
	{
		setName(sFlagStandService);
		propArchivable.setValue(this, false);
	}

	char sFlagStand[] = "FlagStand";

	static Reflection::PropDescriptor<FlagStand, BrickColor> prop_Color("TeamColor", "Data", &FlagStand::getTeamColor,
	    &FlagStand::setTeamColor, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::SignalDesc<FlagStand, void(boost::shared_ptr<Instance>)> event_FlagCaptured(
	    "FlagCaptured", "Player");

	BrickColor FlagStand::getTeamColor() const
	{
		return teamColor;
	}

	FlagStand::FlagStand()
	{
		setName(sFlagStand);
	}

	// Returns the flag rigidly joined to the stand, or null.
	Flag* FlagStand::GetFlag()
	{
		Primitive* primitive = getPrimitive();

		for (RigidJoint* current = primitive->getFirstRigid(); current != NULL;
		    current = primitive->getNextRigid(current))
		{
			for (int i = 0; i < 2; i++)
			{
				Flag* flag = dynamic_cast<Flag*>(PartInstance::fromPrimitive(current->getPrimitive(i))->getParent());
				if (flag)
					return flag;
			}
		}

		return NULL;
	}

	// Places a flag upright on top of the stand if the stand is empty.
	void FlagStand::AffixFlag(Flag* flag)
	{
		if (GetFlag())
			return;

		flag->setParent(getParent());
		PartInstance* handle = flag->getHandle();
		if (!handle)
			return;

		handle->setCoordinateFrame(G3D::CoordinateFrame());

		G3D::Vector3 position = getLocation().translation;
		position.y += 0.5f;
		handle->moveToPoint(position);
		handle->join();
	}

	void FlagStand::setTeamColor(BrickColor color)
	{
		teamColor = color;
		raisePropertyChanged(PartInstance::prop_Color);
	}

	// INFERRED: FlagStand.h defines RegisterFlagStand / UnregisterFlagStand inline in the class
	inline void FlagStandService::RegisterFlagStand(FlagStand* flagStand)
	{
		flagStands.push_back(flagStand);
	}

	inline void FlagStandService::UnregisterFlagStand(FlagStand* flagStand)
	{
		flagStands.remove(flagStand);
	}

	// Handles a character touching the stand while carrying a flag and reports the capture.
	void FlagStand::onEvent_standTouched(boost::shared_ptr<Instance> other)
	{
		Instance* character = other->getParent();
		if (!Humanoid::modelIsCharacter(character))
			return;

		Flag* flag = character->findFirstChildOfType<Flag>();
		if (!flag)
			return;

		Network::Player* player = Network::Players::getPlayerFromCharacter(character);
		if (!player)
			return;
		if (player->getNeutral())
			return;

		if (player->getTeamColor() == getTeamColor() && flag->getTeamColor() != getTeamColor())
		{
			event_FlagCaptured.fire(this, shared_from(player));

			FlagStandService* flagStandService = ServiceProvider::create<FlagStandService>(this);
			FlagStand* stand = flagStandService->FindClosestEmptyStandForFlag(flag);
			if (stand)
				stand->AffixFlag(flag);
		}
	}

	// Registers with the flag stand service and connects or disconnects the touch handler.
	void FlagStand::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider == NULL)
		{
			FlagStandService* flagStandService = newProvider ? newProvider->create<FlagStandService>() : NULL;
			flagStandService->RegisterFlagStand(this);

			standTouched =
			    PartInstance::event_Touched.connect(this, boost::bind(&FlagStand::onEvent_standTouched, this, _1), 10);
		}

		if (newProvider == NULL)
		{
			FlagStandService* flagStandService = oldProvider ? oldProvider->create<FlagStandService>() : NULL;
			flagStandService->UnregisterFlagStand(this);

			standTouched.disconnect();
		}
	}

	char sSpawnLocation[] = "SpawnLocation";
	const char sSpawnerService[] = "SpawnerService";

	Reflection::BoundProp<int, 1> SpawnLocation::prop_Duration("Duration", "Forcefield", &SpawnLocation::duration,
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<bool, 1> SpawnLocation::prop_Neutral("Neutral", "Teams", &SpawnLocation::neutral,
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<bool, 1> SpawnLocation::prop_AllowTeamChangeOnTouch("AllowTeamChangeOnTouch", "Teams",
	    &SpawnLocation::allowTeamChangeOnTouch,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<SpawnLocation, BrickColor>
		prop_TeamColor("TeamColor", "Teams", &SpawnLocation::getTeamColor, &SpawnLocation::setTeamColor,
	    Reflection::PropertyDescriptor::STANDARD);

	BrickColor SpawnLocation::getTeamColor() const
	{
		return teamColor;
	}

	SpawnerService::~SpawnerService()
	{
	}

	// Places a player's model at a random spawn open to their team, adding a temporary force field.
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

	SpawnerService::SpawnerService()
	{
		setName("SpawnerService");
		Instance::propArchivable.setValue(this, false);
	}

	void SpawnerService::ClearSpawners()
	{
		spawners.clear();
	}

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

	// Moves a player to this pad's team when they touch it, if that is allowed.
	// INFERRED: getTeamColor inlined.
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
				player->setTeamColor(getTeamColor());
				player->setNeutral(neutral);
			}
		}
	}

	// Registers the pad with the spawner service and touch events, undoing both on removal.
	void SpawnLocation::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider == NULL)
		{
			spawnerTouched = PartInstance::event_Touched.connect(
				this, boost::bind(&SpawnLocation::onEvent_spawnerTouched, this, _1), 10);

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

	char sSeat[] = "Seat";

	// Connects or disconnects the seat's touch handler as it joins or leaves the game.
	void Seat::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider)
			seatTouched.disconnect();

		if (newProvider)
			seatTouched =
				PartInstance::event_Touched.connect(this, boost::bind(&Seat::onEvent_seatTouched, this, _1), 10);
	}

	Seat::Seat()
		: sleepTime(0.0)
	{
		setName(sSeat);
	}

	// Removes the seat weld when the humanoid stands up and starts the re-seat cooldown.
	void Seat::onEvent_humanoidSeated(bool active)
	{
		if (!active)
		{
			humanoidSeated.disconnect();
			sleepTime = G3D::System::getLocalTime();
			if (weld)
			{
				weld->setParent(NULL);
				weld->setPart0(NULL);
				weld->setPart1(NULL);
				weld.reset();
			}
		}
	}

	// Positions the torso on the seat and welds it there.
	void Seat::seatCharacter(Humanoid* humanoid)
	{
		G3D::CoordinateFrame seatCoord = getCoordinateFrame(); // INFERRED: never read

		G3D::CoordinateFrame C0;
		C0.lookAt(G3D::Vector3(0.0f, -1.0f, 0.0f), G3D::Vector3(0.0f, 0.0f, -1.0f));
		C0.translation = G3D::Vector3(0.0f, 3.0f, 0.0f);

		G3D::CoordinateFrame C1;
		C1.lookAt(G3D::Vector3(0.0f, -1.0f, 0.0f), G3D::Vector3(0.0f, 0.0f, -1.0f));
		C1.translation = G3D::Vector3(0.0f, 0.6f, 0.0f);

		G3D::CoordinateFrame seatWeld = getCoordinateFrame() * C0;
		G3D::CoordinateFrame torsoCoord = seatWeld * C1.inverse();

		Primitive* torsoPrim = humanoid->getTorsoPrimitive();
		// getRootClump()->getRootPrimitive()
		Primitive* root = AssemblyLayout::getRootPrimitive(torsoPrim->getAssembly());
		if (root == torsoPrim)
		{
			torsoPrim->setCoordinateFrame(torsoCoord);
			torsoPrim->setVelocity(Velocity::zero());
		}
		else
		{
			G3D::CoordinateFrame rootOffset = torsoPrim->getCoordinateFrame().toObjectSpace(root->getCoordinateFrame());
			G3D::CoordinateFrame rootCoord = torsoCoord * rootOffset;
			root->setCoordinateFrame(rootCoord);
			root->setVelocity(Velocity::zero());
		}

		// INFERRED: both products are discarded (a compiled-out consistency check).
		G3D::CoordinateFrame seatWeldCoord = getCoordinateFrame() * C0;
		G3D::CoordinateFrame torsoWeldCoord = torsoPrim->getCoordinateFrame() * C1;

		weld = Creatable<Instance>::create<Weld>();
		weld->setName("SeatWeld");
		weld->setPart0(this);
		weld->setPart1(humanoid->getTorso());
		weld->setC0(C0);
		weld->setC1(C1);
		weld->setParent(this);
	}

	// Seats a living, standing humanoid that touches the seat after the cooldown.
	void Seat::onEvent_seatTouched(boost::shared_ptr<Instance> other)
	{
		if (G3D::System::getLocalTime() - sleepTime > 3.0 && !weld)
		{
			if (Instance* parent = other->getParent())
			{
				Humanoid* humanoid = Humanoid::modelIsCharacter(parent);
				if (humanoid && humanoid->getTorso() && !humanoid->getDead() && !humanoid->getSit()
					&& Workspace::contextInWorkspace(humanoid->getTorso()) && Workspace::contextInWorkspace(this))
				{
					humanoidSeated.disconnect();
					seatCharacter(humanoid);
					humanoid->setSit(true);
					humanoidSeated = Humanoid::event_Seated.connect(
						humanoid, boost::bind(&Seat::onEvent_humanoidSeated, this, _1), 10);
				}
			}
		}
	}

	const char sTeams[] = "Teams";

	static Reflection::BoundFuncDesc<Teams, void(void), 0> teams_rebalanceTeamsFunction(&Teams::rebalanceTeams,
	    "RebalanceTeams", Reflection::FunctionDescriptor::NeedTrustedCaller); // 2008 pushes security 0
	static Reflection::BoundFuncDesc<Teams, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(void),
	    0>
	    func_teams(
	        &Teams::getTeams, "GetTeams", Reflection::FunctionDescriptor::NeedTrustedCaller); // 2008 pushes security 0

	Teams::Teams() : teams(std::vector<boost::shared_ptr<Instance> >())
	{
		setName(sTeams);
	}

	Teams::~Teams() {}

	bool Teams::askAddChild(const Instance* instance) const
	{
		return dynamic_cast<const Team*>(instance) != 0;
	}

	bool Teams::teamExists(BrickColor brickColor)
	{
		return getTeamFromTeamColor(brickColor) != NULL;
	}

	// Finds the team with a given color.
	Team* Teams::getTeamFromTeamColor(BrickColor brickColor)
	{
		for (size_t i = 0; i < numChildren(); i++)
		{
			Team* team = dynamic_cast<Team*>(getChild(i));
			if (team && team->getTeamColor() == brickColor)
				return team;
		}

		return NULL;
	}

	// Adds a new team child to the team list.
	void Teams::onChildAdded(Instance* child)
	{
		if (dynamic_cast<Team*>(child))
		{
			boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > >& myTeams = teams.write();
			myTeams->push_back(shared_from(child));
		}
	}

	// Removes a departing team child from the team list.
	void Teams::onChildRemoving(Instance* child)
	{
		if (dynamic_cast<Team*>(child))
		{
			boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > >& myTeams = teams.write();
			myTeams->erase(std::find(myTeams->begin(), myTeams->end(), shared_from(child)));
		}
	}

	void Teams::rebalanceTeams()
	{
		return;
	}

	// Counts non-neutral players of a team color.
	int Teams::getNumPlayersInTeam(BrickColor brickColor)
	{
		int numOfPlayers = 0;

		Network::Players* players = ServiceProvider::find<Network::Players>(this);

		for (size_t i = 0; i < players->numChildren(); i++)
		{
			Network::Player* player = dynamic_cast<Network::Player*>(players->getChild(i));
			if (player)
			{
				if (!player->getNeutral() && player->getTeamColor() == brickColor)
					numOfPlayers++;
			}
		}

		return numOfPlayers;
	}

	// True if any player is on a team.
	bool Teams::isTeamGame()
	{
		Network::Players* players = ServiceProvider::find<Network::Players>(this);

		for (size_t i = 0; i < players->numChildren(); i++)
		{
			Network::Player* player = dynamic_cast<Network::Player*>(players->getChild(i));
			if (player && !player->getNeutral())
				return true;
		}

		return false;
	}

	// Returns the player's team, or null if neutral.
	Team* Teams::getTeamFromPlayer(Network::Player* player)
	{
		if (player->getNeutral())
			return NULL;

		return getTeamFromTeamColor(player->getTeamColor());
	}

	// Returns the team colour of the player who owns the humanoid, or white if none.
	G3D::Color3 Teams::getTeamColorForHumanoid(Humanoid* humanoid)
	{
		Network::Players* players = ServiceProvider::find<Network::Players>(this);

		for (size_t i = 0; i < players->numChildren(); i++)
		{
			Network::Player* player = dynamic_cast<Network::Player*>(players->getChild(i));
			if (player)
			{
				if (!player->getNeutral() && player->getCharacter())
				{
					ModelInstance* character = player->getCharacter();
					if (character->findFirstChildOfType<Humanoid>() == humanoid)
					{
						return player->getTeamColor().color3();
					}
				}
			}
		}

		return G3D::Color3::white();
	}

	// Puts a new player on the auto-assignable team with the fewest players.
	void Teams::assignNewPlayerToTeam(Network::Player* player)
	{
		BrickColor best = BrickColor::lego_28;
		int best_count = 10000;
		bool found = false;

		for (size_t i = 0; i < numChildren(); i++)
		{
			Team* team = dynamic_cast<Team*>(getChild(i));
			if (team && team->getAutoAssignable() == true)
			{
				int count = getNumPlayersInTeam(team->getTeamColor());

				if (count < best_count)
				{
					best = team->getTeamColor();
					best_count = count;
					found = true;
				}
			}
		}

		if (found)
		{
			player->setTeamColor(best);
			player->setNeutral(false);
		}
	}
}
