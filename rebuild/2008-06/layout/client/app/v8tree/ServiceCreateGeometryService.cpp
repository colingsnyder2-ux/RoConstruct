// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/GeometryService.h"
#include "util/Object.h"
#include "v8tree/Service.inl"

namespace RBX
{
	template GeometryService* ServiceProvider::create<GeometryService>() const;
}
