// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/NativeContentProvider.h"
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "util/RunStateOwner.h"
#include "util/Sound.h"
#include "v8datamodel/Visit.h"
#include "util/Object.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"

namespace RBX
{
	template ContentProvider* ServiceProvider::find<ContentProvider>() const; // 0041ed60

	template Visit* ServiceProvider::find<Visit>() const;
}
