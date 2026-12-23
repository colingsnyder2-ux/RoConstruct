// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Instance.h"
#include "util/GuidRegistry.h"
#include <boost/thread/once.hpp>

namespace RBX
{
	extern GuidRegistry* guidRegistry;
	extern boost::once_flag guidRegistryInitialized;
	extern void initializeGuidRegistry();

	struct GuidRegistryLock
	{
		GuidRegistryMutex* mutex;
		bool locked;

		GuidRegistryLock(GuidRegistryMutex& value) : mutex(&value), locked(false)
		{
			mutex->lock();
			locked = true;
		}

		~GuidRegistryLock()
		{
			if (locked)
				mutex->unlock();
		}
	};

	template<class T>
	void GuidItem<T>::registerGuid()
	{
		if (!registeredGuid)
		{
			Guid::Data key;
			guid.extract(key);
			boost::call_once(initializeGuidRegistry, guidRegistryInitialized);
			GuidRegistry* value = guidRegistry;
			GuidRegistryLock lock(value->mutex);
			value->tree[key] = static_cast<Instance*>(this);
		}
		registeredGuid = true;
	}

	template void GuidItem<Instance>::registerGuid();

	template<class T>
	bool GuidItem<T>::lookupByGuid(const Guid::Data& id, T*& item)
	{
		if (id.scope == &Name::getNullName())
		{
			item = NULL;
			return true;
		}
		boost::call_once(initializeGuidRegistry, guidRegistryInitialized);
		GuidRegistry* value = guidRegistry;
		GuidRegistryLock lock(value->mutex);
		std::map<Guid::Data, Instance*>::const_iterator it = value->tree.find(id);
		if (it != value->tree.end())
		{
			item = static_cast<T*>(it->second);
			return true;
		}
		item = NULL;
		return false;
	}

	template bool GuidItem<Instance>::lookupByGuid(const Guid::Data& id, Instance*& item);
}

struct Guid;

bool lookup(const Guid& key, unsigned int* result)
{
	return RBX::GuidItem<RBX::Instance>::lookupByGuid(
	    reinterpret_cast<const RBX::Guid::Data&>(key), *reinterpret_cast<RBX::Instance**>(result));
}
