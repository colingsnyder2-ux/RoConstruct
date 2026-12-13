// 2008-06 native RBX::FlagStandService::FindClosestEmptyStandForFlag 0062c2e0 (inactive), a row of the original
// FlagStand/FlagStandService unit (0062b8f0..0062cf40). FlagStand.cpp / FlagStandService.cpp belong to other
// contributors, so this row lives in its own unit (flags from native-classes/FlagStand.cpp).
// Identity: Flag::onServiceProvider 006194a0 calls 0062c2e0 on the FlagStandService after FindStandWithFlag 0062bfc0
// (see native-classes/FlagClone.cpp) and AffixFlag 0062bdc0s its result; it sits between FindStandWithFlag 0062bfc0
// and the FlagStand constructor 0062c9c0. Shape after the donor tools/openrbx v8datamodel/FlagStand.cpp
// FindClosestEmptyStandForFlag (list walk into a vector, rand() % size).
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/Flag.h"
#include <vector>
#include <stdlib.h>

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
			// The original unit inlines FlagStand::getTeamColor 0062b8f0 (a by-value copy of +0x3fc read before the
			// Flag::getTeamColor call); this unit copies the field the same way.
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

// Layout probe for the inactive native FlagStand header; tests/record_native_flag_family.py checks each function
// body is `mov eax, imm32; ret` with the value from the binary:
//   FlagStand fields: scoped_connection standTouched +0x3e8 and teamColor +0x3fc (constructor 0062c9c0,
//   ~FlagStand 0062cc50, getTeamColor 0062b8f0, setTeamColor 0062cdc0), so teamColor follows the connection by 0x14
//   and the class's own fields end 0x18 after the PartInstance base (virtual bases from +0x400 of 0x41c).
// The absolute offsets are not asserted: the current native PartInstance.h does not have the 2008 non-virtual
// size 0x3e8, so those asserts stay behind NATIVE_FLAGSTAND_LAYOUT until it does.
#include <stddef.h>

struct NativeFlagFamilyLayout
{
	static size_t teamColorAfterConnection()
	{
		return offsetof(RBX::FlagStand, teamColor) - offsetof(RBX::FlagStand, standTouched);
	}
	static size_t connectionSize() { return sizeof(boost::signals::scoped_connection); }
#ifdef NATIVE_FLAGSTAND_LAYOUT
	typedef char StandTouched[offsetof(RBX::FlagStand, standTouched) == 0x3e8 ? 1 : -1];
	typedef char TeamColor[offsetof(RBX::FlagStand, teamColor) == 0x3fc ? 1 : -1];
	typedef char Size[sizeof(RBX::FlagStand) == 0x41c ? 1 : -1];
#endif
};

size_t nativeFlagStandTeamColorAfterConnection() { return NativeFlagFamilyLayout::teamColorAfterConnection(); }
size_t nativeFlagStandConnectionSize() { return NativeFlagFamilyLayout::connectionSize(); }
size_t nativeFlagStandBrickColorSize() { return sizeof(RBX::BrickColor); }

#include "reflection/property.h"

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

// 2008-06 native ServiceProvider::find<DebrisService>() const 005d2530 (placeholder func_005d2530; inactive), emitted by
// the original SpawnLocation unit 005d1ba0..005d39f0 with the boost::shared_ptr<Instance> destructor called out of line
// (00600660), so it is compiled here with the boost-noinline-shared-destructor variant, the same split as
// PlayerServiceFinds.cpp. getClassIndex: call_once 00557330 on callDoGetClassIndex<DebrisService> 005d2170,
// doGetClassIndex 005d1d70 (index 00979d9c); className 005bfe20 (sDebrisService). Its caller create<DebrisService>()
// const 005d2670 inlines the destructor and lives in ServiceProviderSpawnCreate.cpp. The registry's 548 B for 005d2530
// also covers create<DebrisService>() const (005d2670 = 005d2530 + 320).
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/DebrisService.h"

namespace RBX
{
	template<class Class, class Derived, const char* Name>
	const RBX::Name& FactoryProduct<Class, Derived, Name>::className() { return RBX::Name::declare<Name>(); }

	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
	template<class Class> size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class> Class* ServiceProvider::find() const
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
		boost::shared_ptr<Instance> item = findServiceByClassName(Class::className());
		if (!item)
			return NULL;
		service = static_cast<Class*>(item.get());
		serviceArray[index] = item;
		return service;
	}

	template DebrisService* ServiceProvider::find<DebrisService>() const; // 005d2530
}

// 2008-06 native RBX::FlagStandService::FlagStandService 0062ccd0 (inactive), a row of the original FlagStand /
// FlagStandService unit (0062b8f0..0062cf40). FlagStandService.cpp belongs to another contributor, so this row has
// its own unit (flags from native-classes/FlagStand.cpp). Identity: the constructor sets the FlagStandService vtable
// ??_7FlagStandService@RBX@@6B@ 008461ec at +0 after DescribedCreatable<FlagStandService, Instance,
// sFlagStandService>() 0062c820, constructs the flagStands list at +0x130 (list ctor 0061a200), then setName
// (0055af90) with "FlagStandService" (00845f18) and Instance::propArchivable (00973e8c) setValue false (slot 3).
// Shape: 2007 openrbx v8datamodel/FlagStand.cpp FlagStandService::FlagStandService.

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

// 005d2170: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sFlagStandService>();

// 005d7c70: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)

template void RBX::Name::callDoDeclare<RBX::sFlagStandService>();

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
