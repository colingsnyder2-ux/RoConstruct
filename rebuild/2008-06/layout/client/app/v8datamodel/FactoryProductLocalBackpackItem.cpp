// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "v8datamodel/Tool.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"

namespace RBX
{
	template LocalBackpack* ServiceProvider::find<LocalBackpack>() const;
	template LocalBackpack* ServiceProvider::create<LocalBackpack>() const;
}
