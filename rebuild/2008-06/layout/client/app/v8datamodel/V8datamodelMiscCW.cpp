// =============================================================================
// V8datamodelMiscCW.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscCW.cpp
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

// 2008-06 native rows of the Creatable / FactoryProduct block 0048e6e0..004907ff and 00494940..00494a9f inside the
// application range 0048c000..00498000 (Network/Player.cpp unit, inactive). Verified by
// tests/record_native_app_unit48c_2008.py. All headers are read-only here.
//
// The block is one run of compiler-emitted template instances. Each class has up to four bodies:
//   * FactoryProduct<C, D, N>::Creator::create() const (175 B, slot 0 of the Creator vtable 00821768..00821b30):
//     calls Creatable<Instance>::create<C>() and returns it as shared_ptr<Object>;
//   * boost::detail::shared_count(C*, Creatable<Instance>::Deleter) (131 B; counted by creatable-shared-count);
//   * boost::shared_ptr<C>(C*, Creatable<Instance>::Deleter) (171 B, the enable_shared_from_this hook-up);
//   * Creatable<Instance>::create<C>() (120 / 122 B: malloc(sizeof(C)), C(), shared_ptr<C>(p, Deleter())).
// Classes in link order: HopperBin, StarterPackService, LegacyHopperService, Backpack (Creator only; create<Backpack>
// 0048bc20 is counted by app-unit480), SpawnLocation, SpawnerService, ShirtGraphic, Clothing, Pants / Shirt (shared_ptr ctors here,
// create / Creator at 004941d0..004949ff), BodyColors, Skin, Teams, TimerService (Creator only; create<TimerService>
// 0048bcf0 is counted by app-unit480). Humanoid is in AppUnit48C_2008CreatorsHumanoid.cpp (humanoid/Humanoid2008.h).
// sizeof(C) comes from the native headers and is checked by the malloc size each create<C> passes.
#include "v8datamodel/Hopper.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Clothing.h"
#include "v8datamodel/BodyColors.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/TimerService.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only; this is the definition every Creator vtable slot 0 reaches.
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

template boost::shared_ptr<RBX::HopperBin> RBX::Creatable<RBX::Instance>::create<RBX::HopperBin>();
template boost::shared_ptr<RBX::StarterPackService> RBX::Creatable<RBX::Instance>::create<RBX::StarterPackService>();
template boost::shared_ptr<RBX::LegacyHopperService> RBX::Creatable<RBX::Instance>::create<RBX::LegacyHopperService>();
template boost::shared_ptr<RBX::SpawnLocation> RBX::Creatable<RBX::Instance>::create<RBX::SpawnLocation>();
template boost::shared_ptr<RBX::SpawnerService> RBX::Creatable<RBX::Instance>::create<RBX::SpawnerService>();
template boost::shared_ptr<RBX::ShirtGraphic> RBX::Creatable<RBX::Instance>::create<RBX::ShirtGraphic>();
template boost::shared_ptr<RBX::Clothing> RBX::Creatable<RBX::Instance>::create<RBX::Clothing>();
// create<Pants> 004941d0 / create<Shirt> 00494250: explicitly instantiated in AppUnit48C_2008ClothingThunks.cpp.
template boost::shared_ptr<RBX::BodyColors> RBX::Creatable<RBX::Instance>::create<RBX::BodyColors>();
template boost::shared_ptr<RBX::Skin> RBX::Creatable<RBX::Instance>::create<RBX::Skin>();
template boost::shared_ptr<RBX::Teams> RBX::Creatable<RBX::Instance>::create<RBX::Teams>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::HopperBin, RBX::BackpackItem, RBX::sHopperBin>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::StarterPackService, RBX::Hopper, RBX::sStarterPackService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::LegacyHopperService, RBX::Hopper, RBX::sLegacyHopperService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Backpack, RBX::Hopper, RBX::sBackpack>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::SpawnLocation, RBX::PartInstance, RBX::sSpawnLocation>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::SpawnerService, RBX::Instance, RBX::sSpawnerService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ShirtGraphic, RBX::CharacterAppearance, RBX::sShirtGraphic>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Clothing, RBX::CharacterAppearance, RBX::sClothing>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Pants, RBX::Clothing, RBX::sPants>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Shirt, RBX::Clothing, RBX::sShirt>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyColors, RBX::CharacterAppearance, RBX::sBodyColors>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Skin, RBX::CharacterAppearance, RBX::sSkin>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Teams, RBX::Instance, RBX::sTeams>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::TimerService, RBX::Instance, RBX::sTimerService>::Creator::create() const;

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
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

// INFERRED: no class headers were available, so the layout is described only by raw offsets.

extern "C" int fn_006a0920(int a1);
extern "C" void __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* typeInfo);
extern "C" void __fastcall fn_00446110(void* self, int unusedEdx, char* a, char* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

// INFERRED: type_info of the enum type lives at 0x95203c
extern "C" char g_0095203c[];
// INFERRED: vtable of the BinType enum descriptor
extern "C" char g_0083aeb4[];

// INFERRED: 0x18-byte container (head node pointer at +0, size-like fields at +0xc..+0x14)
static inline void initContainer(char* base)
{
    int* node = (int*)fn_006a0920(4);
    int head;
    if (node != 0) {
        *node = (int)base;
        head = (int)node;
    } else {
        head = 0;
    }
    *(int*)base = head;
    *(int*)(base + 0x0c) = 0;
    *(int*)(base + 0x10) = 0;
    *(int*)(base + 0x14) = 0;
}

extern "C" void* __fastcall fn_005d0140(void* self, int unusedEdx)
{
    char* p = (char*)self;
    char a, b;

    fn_0056c590(self, 0, "BinType", (const void*)g_0095203c);
    *(void**)p = (void*)g_0083aeb4; // INFERRED: vtable of the BinType descriptor
    fn_00446110(p + 0x30, 0, &b, &a);
    fn_00446110(p + 0x50, 0, &b, &a);
    initContainer(p + 0x70);
    initContainer(p + 0x88);
    initContainer(p + 0xa0);
    initContainer(p + 0xb8);
    initContainer(p + 0xd0);

    fn_0064d530(self, 0, 0, "Script");
    fn_0064d530(self, 0, 1, "GameTool");
    fn_0064d530(self, 0, 2, "Grab");
    fn_0064d530(self, 0, 3, "Clone");
    fn_0064d530(self, 0, 4, "Hammer");
    fn_0064d530(self, 0, 5, "Slingshot");
    fn_0064d530(self, 0, 6, "Rocket");
    fn_0064d530(self, 0, 7, "Laser");
    return self;
}
