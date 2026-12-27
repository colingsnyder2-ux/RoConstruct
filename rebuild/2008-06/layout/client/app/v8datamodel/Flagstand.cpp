// Flagstand.cpp
// Flag stand: holds a flag and handles players touching it with a captured flag.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/DebrisService.h"
#include "humanoid/Humanoid2008.h"
#include "Network/Players.h"
#include "reflection/reflection.inl"

namespace RBX
{
	// Picks an empty stand of the flag's team colour to return the flag to.
	// 0062c2e0.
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

FlagStand* FlagStandService::FindStandWithFlag(Flag* f) {
 if (flagStands.empty()) return NULL;
 for (std::list<FlagStand*>::const_iterator iter=flagStands.begin();iter!=flagStands.end();iter++)
  if ((*iter)->GetFlag()==f) return *iter;
 return NULL;
}

	const char sFlagStandService[] = "FlagStandService";

	// 0062ccd0
	FlagStandService::FlagStandService()
	{
		setName(sFlagStandService);
		propArchivable.setValue(this, false);
	}

	char sFlagStand[] = "FlagStand"; // 0095be6c (doDeclare 005bf8e0, classDescriptor 005c38f0, constructor setName)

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
}
