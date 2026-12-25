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
}

namespace RBX {
FlagStand* FlagStandService::FindStandWithFlag(Flag* f) {
 if (flagStands.empty()) return NULL;
 for (std::list<FlagStand*>::const_iterator iter=flagStands.begin();iter!=flagStands.end();iter++)
  if ((*iter)->GetFlag()==f) return *iter;
 return NULL;
}
}

namespace RBX {
class FlagStand;
class PartInstance;
extern char sFlagStand[];

template<class Class, class Base, const char* ClassName>
class FactoryProduct;
}

typedef RBX::FactoryProduct<RBX::FlagStand, RBX::PartInstance,
    RBX::sFlagStand> FlagStandFactoryProduct;

// INFERRED: Storage view exposes the constructor's hidden most-derived flag.
struct FlagStandFactoryProductStorage
{
    unsigned int data[257];
    void __thiscall constructPartInstanceBase(int mostDerived);
};

#pragma comment(linker, "/alternatename:?constructPartInstanceBase@FlagStandFactoryProductStorage@@QAEXH@Z=??0PartInstance@RBX@@QAE@XZ")

extern "C" {
extern char g_00849e6c[];
extern char g_00846144[];
extern char g_0084601c[];
extern char g_00846010[];
extern char g_00846008[];
extern char g_00846000[];
extern char g_00845ff0[];
extern char g_00845fe0[];
extern char g_00845fd0[];
extern char g_00845fc0[];
extern char g_00845fb0[];
extern char g_00845fa0[];
extern char g_00845f94[];
extern char g_00845f84[];
extern char g_00845f78[];
extern char g_00845f60[];
extern char g_00845f54[];
extern char g_00845f4c[];
extern char g_00845f30[];
}

// MSVC 2008 byte match unverified for this translation unit.
extern "C" FlagStandFactoryProduct* __fastcall fn_0062bc80(
    FlagStandFactoryProduct* self, int unusedEdx, int initialize)
{
    FlagStandFactoryProductStorage* storage =
        reinterpret_cast<FlagStandFactoryProductStorage*>(self);
    volatile int state = 0;

    if (initialize)
    {
        storage->data[0x134 / 4] = reinterpret_cast<unsigned int>(g_00849e6c);
        storage->data[0x400 / 4] = reinterpret_cast<unsigned int>(g_00846144);
    }

    storage->constructPartInstanceBase(0);

    unsigned int* table = (unsigned int*)storage->data[0x134 / 4];

    storage->data[0] = reinterpret_cast<unsigned int>(g_0084601c);
    storage->data[0x10 / 4] = reinterpret_cast<unsigned int>(g_00846010);
    storage->data[0x14 / 4] = reinterpret_cast<unsigned int>(g_00846008);
    storage->data[0x20 / 4] = reinterpret_cast<unsigned int>(g_00846000);
    storage->data[0x24 / 4] = reinterpret_cast<unsigned int>(g_00845ff0);
    storage->data[0x44 / 4] = reinterpret_cast<unsigned int>(g_00845fe0);
    storage->data[0x64 / 4] = reinterpret_cast<unsigned int>(g_00845fd0);
    storage->data[0x84 / 4] = reinterpret_cast<unsigned int>(g_00845fc0);
    storage->data[0xa4 / 4] = reinterpret_cast<unsigned int>(g_00845fb0);
    storage->data[0xc4 / 4] = reinterpret_cast<unsigned int>(g_00845fa0);
    storage->data[0x130 / 4] = reinterpret_cast<unsigned int>(g_00845f94);
    storage->data[0x1a0 / 4] = reinterpret_cast<unsigned int>(g_00845f84);
    storage->data[0x1c0 / 4] = reinterpret_cast<unsigned int>(g_00845f78);
    storage->data[0x1cc / 4] = reinterpret_cast<unsigned int>(g_00845f60);

    *(unsigned int*)((char*)storage + 0x134 + table[1]) =
        reinterpret_cast<unsigned int>(g_00845f54);
    *(unsigned int*)((char*)storage + 0x134 +
        ((unsigned int*)storage->data[0x134 / 4])[2]) =
        reinterpret_cast<unsigned int>(g_00845f4c);
    *(unsigned int*)((char*)storage + 0x134 +
        ((unsigned int*)storage->data[0x134 / 4])[3]) =
        reinterpret_cast<unsigned int>(g_00845f30);

    unsigned int offset = ((unsigned int*)storage->data[0x134 / 4])[1];
    *(unsigned int*)((char*)storage + 0x130 + offset) = offset - 0x2b8;

    offset = ((unsigned int*)storage->data[0x134 / 4])[2];
    *(unsigned int*)((char*)storage + 0x130 + offset) = offset - 0x2c0;

    offset = ((unsigned int*)storage->data[0x134 / 4])[3];
    *(unsigned int*)((char*)storage + 0x130 + offset) = offset - 0x2c8;

    return self;
}

namespace RBX
{
	template DebrisService* ServiceProvider::find<DebrisService>() const; // 005d2530
}

namespace RBX
{
	const char sFlagStandService[] = "FlagStandService"; // 00845f18 (mangled $1?sFlagStandService@2@3QBDB)

	// 0062ccd0
	FlagStandService::FlagStandService()
	{
		setName(sFlagStandService);
		propArchivable.setValue(this, false);
	}
}

extern "C" char g_0084616c[];
extern "C" char g_0084617c[];
extern "C" char g_0084618c[];
extern "C" char g_0084619c[];
extern "C" char g_008461ac[];
extern "C" char g_008461bc[];
extern "C" char g_008461cc[];
extern "C" char g_008461d4[];
extern "C" char g_008461dc[];
extern "C" char g_008461ec[];

// INFERRED: 1-arg __thiscall helpers take ecx only (no edx use).
extern "C" void __fastcall fn_00682b40(void* list);
extern "C" void __cdecl fn_006a067a(void* p);
extern "C" void __fastcall fn_0062ba70(void* self);

extern "C" void __fastcall fn_0062c1c0(char* self, int unusedEdx)
{
    void* list = self + 0x130;

    *(unsigned int*)(self + 0x000) = (unsigned int)g_008461ec;
    *(unsigned int*)(self + 0x010) = (unsigned int)g_008461dc;
    *(unsigned int*)(self + 0x014) = (unsigned int)g_008461d4;
    *(unsigned int*)(self + 0x020) = (unsigned int)g_008461cc;
    *(unsigned int*)(self + 0x024) = (unsigned int)g_008461bc;
    *(unsigned int*)(self + 0x044) = (unsigned int)g_008461ac;
    *(unsigned int*)(self + 0x064) = (unsigned int)g_0084619c;
    *(unsigned int*)(self + 0x084) = (unsigned int)g_0084618c;
    *(unsigned int*)(self + 0x0a4) = (unsigned int)g_0084617c;
    *(unsigned int*)(self + 0x0c4) = (unsigned int)g_0084616c;

    fn_00682b40(list);
    fn_006a067a(*(void**)list);
    fn_0062ba70(self);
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
