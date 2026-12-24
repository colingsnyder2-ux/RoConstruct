// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "v8datamodel/ChangeHistoryService.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"

namespace RBX
{
	extern char sChangeHistoryService[];

#ifndef SERVICE_HISTORY_CREATE_ONLY
	template<>
	inline const Name& Name::doDeclare<sChangeHistoryService>()
	{
		static const Name& name = declare(RBX::sChangeHistoryService, -1);
		return name;
	}
#endif
#ifndef SERVICE_HISTORY_CREATE_ONLY
#endif

#ifndef SERVICE_HISTORY_CREATE_ONLY

	template ChangeHistoryService* ServiceProvider::find<ChangeHistoryService>() const;
#endif
#ifndef SERVICE_HISTORY_FIND_ONLY

	template ChangeHistoryService* ServiceProvider::create<ChangeHistoryService>() const;
#endif
}
