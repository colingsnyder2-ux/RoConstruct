// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/DataModel.h"
#include "Network/Players.h"
#include "v8datamodel/Backpack.h"
#include "StandardVerbs.h"
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "util/MarshalWindow.h"
#include <map>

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

// ---- merged from MarshalWindowGlobals.cpp ----
namespace RBX
{
	std::map<DWORD, CMarshalWindow*> marshalWindows;
	ATL::CCriticalSection marshalRegistryLock;
}

template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<unsigned long const, RBX::CMarshalWindow*> > >;
template class std::_Tmap_traits<unsigned long, RBX::CMarshalWindow*, std::less<unsigned long>,
    std::allocator<std::pair<unsigned long const, RBX::CMarshalWindow*> >, 0>;
template class std::_Tree<std::_Tmap_traits<unsigned long, RBX::CMarshalWindow*, std::less<unsigned long>,
    std::allocator<std::pair<unsigned long const, RBX::CMarshalWindow*> >, 0> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<unsigned long, RBX::CMarshalWindow*,
    std::less<unsigned long>, std::allocator<std::pair<unsigned long const, RBX::CMarshalWindow*> >, 0> >::_Node*>;
template class std::allocator<std::pair<unsigned long const, RBX::CMarshalWindow*> >;
template class std::map<unsigned long, RBX::CMarshalWindow*, std::less<unsigned long>,
    std::allocator<std::pair<unsigned long const, RBX::CMarshalWindow*> > >;
