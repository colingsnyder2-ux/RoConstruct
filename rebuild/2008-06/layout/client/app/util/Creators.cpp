// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/RunStateOwner.h"
#include "v8datamodel/DebugSettings.h"
#include "CRenderSettings.h"
#include "v8datamodel/Team.h"
#include "Network/Player.h"
#include "v8datamodel/Selection.h"
#include "util/Object.h"

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template boost::shared_ptr<RBX::RunService> RBX::Creatable<RBX::Instance>::create<RBX::RunService>();
template boost::shared_ptr<RBX::DebugSettings> RBX::Creatable<RBX::Instance>::create<RBX::DebugSettings>();
template boost::shared_ptr<CRenderSettings> RBX::Creatable<RBX::Instance>::create<CRenderSettings>();
template boost::shared_ptr<RBX::Team> RBX::Creatable<RBX::Instance>::create<RBX::Team>();
template boost::shared_ptr<RBX::Network::Player> RBX::Creatable<RBX::Instance>::create<RBX::Network::Player>();
template boost::shared_ptr<RBX::Selection> RBX::Creatable<RBX::Instance>::create<RBX::Selection>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::RunService, RBX::Instance, RBX::sRunService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::DebugSettings, RBX::GlobalSettings::Item, RBX::sDebugSettings>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<CRenderSettings, RBX::GlobalSettings::Item, sRenderSettings>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Team, RBX::Instance, RBX::sTeam>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Network::Player, RBX::Instance, RBX::Network::sPlayer>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Selection, RBX::Instance, RBX::sSelection>::Creator::create() const;

template class boost::shared_ptr<CRenderSettings>;
template class boost::shared_ptr<RBX::DebugSettings>;
template class boost::shared_ptr<RBX::Network::Player>;
