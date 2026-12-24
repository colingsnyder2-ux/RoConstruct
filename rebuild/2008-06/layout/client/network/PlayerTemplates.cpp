// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Name.h"
#include "v8tree/Service.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Clothing.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Hopper.h"
#include <G3D/Rect2D.h>
#include <G3D/Array.h>
#include "reflection/signal.h"
#include "v8tree/Service.inl"
#include "reflection/signal.inl"

namespace RBX
{
	template const Name& Name::declare<sWorkspace>();
	template const Name& Name::declare<sShirtGraphic>();
	template const Name& Name::declare<sClothing>();
	template const Name& Name::declare<sPants>();
	template const Name& Name::declare<sShirt>();
	template const Name& Name::declare<sSkin>();
	template const Name& Name::declare<sTeams>();

	template size_t ServiceProvider::getClassIndex<TimerService>();
	template size_t ServiceProvider::getClassIndex<Workspace>();
	template size_t ServiceProvider::getClassIndex<SpawnerService>();
	template size_t ServiceProvider::getClassIndex<StarterPackService>();

}

template boost::signals::connection RBX::Reflection::SignalDescImpl<2,
    void(std::string, boost::shared_ptr<RBX::Instance>)>::connectGeneric(RBX::Reflection::SignalInstance*,
    RBX::Reflection::GenericSlotWrapper*, boost::signals::connect_position) const;

template void G3D::Array<G3D::Rect2D>::append(const G3D::Rect2D&);
