// Native client helper recovered from Roblox.exe 0049ba80.
// Disassembly proves null-scope success with null output, registry lock, map search,
// found-value output, and false/null on miss. Build the map search through recovered types.
#include "v8tree/Instance.h"
#include "util/GuidRegistry.h"
#include <boost/thread/once.hpp>

namespace RBX {
extern GuidRegistry* guidRegistry;
extern boost::once_flag guidRegistryInitialized;
extern void initializeGuidRegistry();

struct GuidRegistryLookupLock {
    GuidRegistryMutex& mutex;
    explicit GuidRegistryLookupLock(GuidRegistryMutex& value) : mutex(value) { mutex.lock(); }
    ~GuidRegistryLookupLock() { mutex.unlock(); }
};

template<class T>
bool GuidItem<T>::sub_0049ba80(const Guid::Data& id, T*& item)
{
    if (id.scope == &Name::getNullName()) {
        item = 0;
        return true;
    }

    boost::call_once(initializeGuidRegistry, guidRegistryInitialized);
    GuidRegistry* value = guidRegistry;
    GuidRegistryLookupLock lock(value->mutex);
    std::map<Guid::Data, Instance*>::iterator found = value->tree.find(id);
    if (found == value->tree.end()) {
        item = 0;
        return false;
    }
    item = static_cast<T*>(found->second);
    return true;
}

template bool GuidItem<Instance>::sub_0049ba80(const Guid::Data&, Instance*&);
}
