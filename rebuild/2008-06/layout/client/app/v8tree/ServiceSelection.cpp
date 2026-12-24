// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "v8datamodel/Selection.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"

namespace RBX
{
	template Selection* ServiceProvider::find<Selection>() const;
}
