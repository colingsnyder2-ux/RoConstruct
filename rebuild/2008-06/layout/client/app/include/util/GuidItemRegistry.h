// GuidItemRegistry.h
// Shared declarations of GuidItemRegistry.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8tree/Instance.h"
#include "util/GuidRegistry.h"
#include "InstanceGuidRegistry.h"

namespace RBX
{
	// Records this instance in the registry under its id, once.
	template<class T>
	void GuidItem<T>::registerGuid()
	{
		if (!registeredGuid)
		{
			Guid::Data key;
			guid.extract(key);
			boost::call_once(initializeGuidRegistry, guidRegistryInitialized);
			GuidRegistry* value = guidRegistry;
			boost::recursive_mutex::scoped_lock lock(value->mutex);
			value->tree[key] = static_cast<Instance*>(this);
		}
		registeredGuid = true;
	}

	// Finds the instance for an id; an empty scope means null.
	template<class T>
	bool GuidItem<T>::lookupByGuid(const Guid::Data& id, T*& item)
	{
		if (id.scope->empty())
		{
			item = NULL;
			return true;
		}
		boost::call_once(initializeGuidRegistry, guidRegistryInitialized);
		GuidRegistry* value = guidRegistry;
		boost::recursive_mutex::scoped_lock lock(value->mutex);
		std::map<Guid::Data, Instance*>::const_iterator it = value->tree.find(id);
		if (it != value->tree.end())
		{
			item = static_cast<T*>(it->second);
			return true;
		}
		item = NULL;
		return false;
	}
}
