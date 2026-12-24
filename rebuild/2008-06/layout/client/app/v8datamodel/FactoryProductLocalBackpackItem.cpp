// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "v8datamodel/Tool.h"
#include "util/Object.h"
#include <boost/bind.hpp>
#include "util/Object.inl"
#include "v8tree/Service.inl"

namespace RBX
{
	template LocalBackpack* ServiceProvider::find<LocalBackpack>() const;
	template LocalBackpack* ServiceProvider::create<LocalBackpack>() const;
}

template boost::_bi::bind_t<std::string, std::string (*)(std::string, std::string),
    boost::_bi::list2<boost::_bi::value<std::string>, boost::_bi::value<std::string> > >
    boost::bind<std::string, std::string, std::string, std::string, std::string>(
        std::string (*)(std::string, std::string), std::string, std::string);

template boost::shared_ptr<RBX::LocalBackpackItem> RBX::Creatable<RBX::Instance>::create<RBX::LocalBackpackItem>();
template boost::shared_ptr<RBX::Tool> RBX::Creatable<RBX::Instance>::create<RBX::Tool>();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::LocalBackpackItem, RBX::Widget,
    RBX::sLocalBackpackItem>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::LocalBackpack, RBX::RelativePanel,
    RBX::sLocalBackpack>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Tool, RBX::BackpackItem, RBX::sTool>::Creator::create()
    const;
