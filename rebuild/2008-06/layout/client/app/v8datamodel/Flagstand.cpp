// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/DebrisService.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"
#include "humanoid/Humanoid2008.h"
#include "Network/Players.h"
#include "reflection/reflection.inl"

namespace RBX
{
	// 0062c2e0: flagStands +0x144 (list head), checked list iterators (_invalid_parameter_noinfo); per stand the
	// inline FlagStand teamColor +0x3fc against Flag::getTeamColor 00618380 and FlagStand::GetFlag 0062b900, then
	// vector<FlagStand*>::push_back 004213a0; rand() % size picks the result.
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
}

struct NativeFlagFamilyLayout
{
	static size_t teamColorAfterConnection()
	{
		return offsetof(RBX::FlagStand, teamColor) - offsetof(RBX::FlagStand, standTouched);
	}
	static size_t connectionSize() { return sizeof(boost::signals::scoped_connection); }
};

size_t nativeFlagStandTeamColorAfterConnection() { return NativeFlagFamilyLayout::teamColorAfterConnection(); }
size_t nativeFlagStandConnectionSize() { return NativeFlagFamilyLayout::connectionSize(); }
size_t nativeFlagStandBrickColorSize() { return sizeof(RBX::BrickColor); }

namespace RBX {
FlagStandService::~FlagStandService() {}

FlagStand* FlagStandService::FindStandWithFlag(Flag* f) {
 if (flagStands.empty()) return NULL;
 for (std::list<FlagStand*>::const_iterator iter=flagStands.begin();iter!=flagStands.end();iter++)
  if ((*iter)->GetFlag()==f) return *iter;
 return NULL;
}

	template DebrisService* ServiceProvider::find<DebrisService>() const; // 005d2530

	const char sFlagStandService[] = "FlagStandService";

	// 0062ccd0
	FlagStandService::FlagStandService()
	{
		setName(sFlagStandService);
		propArchivable.setValue(this, false);
	}
}

template void RBX::Name::callDoDeclare<RBX::sFlagStandService>();
template void RBX::Name::callDoDeclare<RBX::sFlagStandService>();

namespace RBX
{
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

template class std::_Vector_const_iterator<RBX::Primitive const*, std::allocator<RBX::Primitive const*> >;
template class std::_Vector_iterator<RBX::Primitive const*, std::allocator<RBX::Primitive const*> >;
