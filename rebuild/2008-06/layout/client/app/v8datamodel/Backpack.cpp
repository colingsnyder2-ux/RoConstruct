// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/Workspace.h"
#include "Network/Players.h"
#include "reflection/reflection.inl"
#include "v8datamodel/DataModel.h"
#include "StandardVerbs.h"
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "v8datamodel/Hopper.h"
extern "C" char g_0083ba4c[]; // INFERRED: unnamed global at 0x0083ba4c in the original
extern "C" char g_0083ba68[]; // INFERRED: unnamed global at 0x0083ba68 in the original
extern "C" char g_0083ba70[]; // INFERRED: unnamed global at 0x0083ba70 in the original
extern "C" char g_0083ba7c[]; // INFERRED: unnamed global at 0x0083ba7c in the original
extern "C" char g_0083ba94[]; // INFERRED: unnamed global at 0x0083ba94 in the original
extern "C" char g_0083baa0[]; // INFERRED: unnamed global at 0x0083baa0 in the original
extern "C" char g_0083bab0[]; // INFERRED: unnamed global at 0x0083bab0 in the original
extern "C" char g_0083babc[]; // INFERRED: unnamed global at 0x0083babc in the original
extern "C" char g_0083bacc[]; // INFERRED: unnamed global at 0x0083bacc in the original
extern "C" char g_0083badc[]; // INFERRED: unnamed global at 0x0083badc in the original
extern "C" char g_0083baec[]; // INFERRED: unnamed global at 0x0083baec in the original
extern "C" char g_0083bafc[]; // INFERRED: unnamed global at 0x0083bafc in the original
extern "C" char g_0083bb0c[]; // INFERRED: unnamed global at 0x0083bb0c in the original
extern "C" char g_0083bb1c[]; // INFERRED: unnamed global at 0x0083bb1c in the original
extern "C" char g_0083bb24[]; // INFERRED: unnamed global at 0x0083bb24 in the original
extern "C" char g_0083bb2c[]; // INFERRED: unnamed global at 0x0083bb2c in the original
extern "C" char g_0083bb3c[]; // INFERRED: unnamed global at 0x0083bb3c in the original
// INFERRED: class type unknown; target is a destructor-like body that resets vtables then tail-jumps to a shared cleanup.

extern "C" void __fastcall fn_005d1bb0(void* self, int unusedEdx)
{
	char* p = (char*)self;
	int* table = *(int**)(p + 0x134);

	*(int*)(p + 0x000) = ((int)&g_0083bb3c);
	*(int*)(p + 0x010) = ((int)&g_0083bb2c);
	*(int*)(p + 0x014) = ((int)&g_0083bb24);
	*(int*)(p + 0x020) = ((int)&g_0083bb1c);
	*(int*)(p + 0x024) = ((int)&g_0083bb0c);
	*(int*)(p + 0x044) = ((int)&g_0083bafc);
	*(int*)(p + 0x064) = ((int)&g_0083baec);
	*(int*)(p + 0x084) = ((int)&g_0083badc);
	*(int*)(p + 0x0a4) = ((int)&g_0083bacc);
	*(int*)(p + 0x0c4) = ((int)&g_0083babc);
	*(int*)(p + 0x130) = ((int)&g_0083bab0);
	*(int*)(p + 0x1a0) = ((int)&g_0083baa0);
	*(int*)(p + 0x1c0) = ((int)&g_0083ba94);
	*(int*)(p + 0x1cc) = ((int)&g_0083ba7c);

	*(int*)(p + table[1] + 0x134) = ((int)&g_0083ba70);
	table = *(int**)(p + 0x134);
	*(int*)(p + table[2] + 0x134) = ((int)&g_0083ba68);
	table = *(int**)(p + 0x134);
	*(int*)(p + table[3] + 0x134) = ((int)&g_0083ba4c);

	table = *(int**)(p + 0x134);
	int offset = table[1];
	*(int*)(p + offset + 0x130) = offset - 0x2b8;
	table = *(int**)(p + 0x134);
	offset = table[2];
	*(int*)(p + offset + 0x130) = offset - 0x2c0;
	table = *(int**)(p + 0x134);
	offset = table[3];
	*(int*)(p + offset + 0x130) = offset - 0x2c8;

	((RBX::PartInstance*)self)->RBX::PartInstance::~PartInstance();
}

namespace RBX
{
	const char sBackpack[] = "Backpack"; // 0083b738 (doDeclare 00489e1b, classDescriptor 005c0189)

	// Names the Hopper.cpp descriptor object (00979cf4, dynamic initializer 007f5e30). INFERRED: external linkage; in
	// Hopper.cpp it is still `static` (proposal to its owner), so this declaration only fixes the relocation identity.
	extern Reflection::EnumPropDescriptor<HopperBin, HopperBin::BinType> desc_BinType;

	// 005d16d0
	void HopperBin::setBinType(const BinType value)
	{
		if (value != binType)
		{
			binType = value;
			raisePropertyChanged(desc_BinType);
			if (binType != SCRIPT_BIN)
			{
				std::string name = Reflection::EnumDesc<BinType>::singleton().convertToString(binType);
				setLegacyTextureName(name);
			}
		}
	}

	Backpack::Backpack()
	{
		setName("Backpack");
	}

	// 005d18e0
	IScriptOwner* Backpack::scriptShouldRun(Script* script)
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (workspace)
		{
			bool isLocalBackpack = getParent() == Network::Players::findLocalPlayer(this);
			bool backend = Network::Players::backendProcessing(this, true);
			bool isLocalScript = dynamic_cast<LocalScript*>(script) != NULL;
			bool inHopperBin = dynamic_cast<HopperBin*>(script->getParent()) != NULL;

			if (!isLocalScript)
			{
				if (!(inHopperBin && isLocalBackpack) && !backend)
					return NULL;
			}
			else if (!isLocalBackpack)
				return NULL;
			return workspace;
		}
		return NULL;
	}
}

template class boost::shared_ptr<RBX::GuiItem>;

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Backpack, RBX::Hopper,
    RBX::sBackpack>::Creator::create() const;

namespace RBX
{

	static __declspec(noinline) void checkRunPermissions(Instance* instance)
	{
		if (Network::Client::clientIsPresent(instance, true) && !Network::Server::serverIsPresent(instance, true))
		{
			std::string message("Insufficinet permissions");
			throw std::runtime_error(message);
		}
	}

	bool ClearBackpack::isEnabled() const
	{
		Network::Player* player = Network::Players::findLocalPlayer(dataModel);
		if (player)
		{
			Backpack* backpack = player->getPlayerBackpack();
			if (backpack)
				return backpack->numChildren() > 0;
		}
		return false;
	}

	void ClearBackpack::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		if (Network::Player* player = Network::Players::findLocalPlayer(dataModel))
			player->getPlayerBackpack()->removeAllChildren();
	}

	ClearBackpack::ClearBackpack(DataModel* dm)
	    : Verb(dm ? static_cast<VerbContainer*>(dm) : 0, std::string("ClearBackpack")),
	      dataModel(dm)
	{
	}
}

namespace RBX
{

	bool ClearStarterpack::isEnabled() const
	{
		if (dataModel)
		{
			StarterPackService* starter =
			    ServiceProvider::find<StarterPackService>(static_cast<const ServiceProvider*>(dataModel));
			if (starter)
				return starter->numChildren() > 0;
		}
		return false;
	}

	void ClearStarterpack::doIt(IDataState*)
	{
		checkRunPermissions(dataModel);
		StarterPackService* starter =
		    ServiceProvider::find<StarterPackService>(static_cast<const ServiceProvider*>(dataModel));
		if (starter)
			starter->removeAllChildren();
	}

	ClearStarterpack::ClearStarterpack(RBX::DataModel* dm) : Verb(dm, std::string("ClearStarterpack")), dataModel(dm) {}
}
