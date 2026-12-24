// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/TimerService.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"

namespace RBX
{
	template StarterPackService* ServiceProvider::find<StarterPackService>() const; // 00490d70
	template TimerService* ServiceProvider::find<TimerService>() const;             // 00490f10
}
