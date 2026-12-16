// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// One-build link TU: GuidItem<Instance>::registerGuid (exe 0049bba0), referenced by PartInstance / PartInstanceLifetime /
// Players / IdSerializer and defined by no layout or native unit. Counterpart of the GuidItem<Instance> destructor in
// native-classes/GuidItem.cpp (same registry: singleton 009705e8, once flag 009706bc, init 0049a040, mutex at +0x20).
// Body from the disassembly: unless already registered, copy the Guid::Data (scope Name*, index), call_once the registry
// init, lock the mutex, tree[key] = this, unlock, then mark registered.
#include "v8tree/Instance.h"
#include "util/GuidRegistry.h"
#include <boost/thread/once.hpp>
namespace RBX {
extern GuidRegistry* guidRegistry;
extern boost::once_flag guidRegistryInitialized;
extern void initializeGuidRegistry();
struct GuidRegistryLock {
    GuidRegistryMutex* mutex; bool locked;
    GuidRegistryLock(GuidRegistryMutex& value) : mutex(&value), locked(false) { mutex->lock(); locked = true; }
    ~GuidRegistryLock() { if (locked) mutex->unlock(); }
};
template<class T> void GuidItem<T>::registerGuid()
{
    if (!registeredGuid) {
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

	// 0049ba80: null scope gives NULL and true; else lock the registry and find the Guid::Data.
	template<class T> bool GuidItem<T>::sub_0049ba80(const Guid::Data& id, T*& item)
	{
		if (id.scope == &Name::getNullName()) {
			item = NULL;
			return true;
		}
		boost::call_once(initializeGuidRegistry, guidRegistryInitialized);
		GuidRegistry* value = guidRegistry;
		GuidRegistryLock lock(value->mutex);
		std::map<Guid::Data, Instance*>::const_iterator it = value->tree.find(id);
		if (it != value->tree.end()) {
			item = static_cast<T*>(it->second);
			return true;
		}
		item = NULL;
		return false;
	}
	template bool GuidItem<Instance>::sub_0049ba80(const Guid::Data& id, Instance*& item);
}

// lookup: the name StreamingExtraA.cpp uses for 0049ba80 (same map; Guid matches Guid::Data, value is the Instance*).
struct Guid;
bool lookup(const Guid& key, unsigned int* result)
{
	return RBX::GuidItem<RBX::Instance>::sub_0049ba80(reinterpret_cast<const RBX::Guid::Data&>(key), *reinterpret_cast<RBX::Instance**>(result));
}
