// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Service.h"
#include "v8datamodel/FlagStandService.h"
#include <boost/thread/once.hpp>
#include "util/Object.inl"
#include "v8tree/Service.inl"

extern template boost::shared_ptr<RBX::Instance>::~shared_ptr();

namespace RBX
{
	template FlagStandService* ServiceProvider::find<FlagStandService>() const; // 00619080
}
