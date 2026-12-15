// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_repl
// 2008-06 004b3760 called as GuidItem<Instance>::unregisterGuid by Replicator::readInstanceNew 004b7250
// (_scratch_repl/util/GuidItem.h). The census symbol for 004b3760 is ??1?$GuidItem@VInstance@RBX@@@RBX@@QAE@XZ: the
// destructor body, which the original calls directly on the live instance. The same body as native-classes/GuidItem.cpp
// ~GuidItem (registry erase under GuidRegistryMutex, then registeredGuid = false). It is spelled out rather than
// calling ~GuidItem() explicitly because clang's destructor re-stores the GuidItem vptr (Instance's primary base).
#include "v8tree/Instance.h"
#include "util/GuidRegistry.h"
#include <boost/thread/once.hpp>

namespace RBX
{
	extern GuidRegistry* guidRegistry;
	extern boost::once_flag guidRegistryInitialized;
	extern void initializeGuidRegistry();

	template<> void GuidItem<Instance>::unregisterGuid()
	{
		if (registeredGuid)
		{
			Guid::Data key;
			guid.extract(key);
			boost::call_once(initializeGuidRegistry, guidRegistryInitialized);
			GuidRegistry* value = guidRegistry;
			value->mutex.lock();
			value->tree.erase(key);
			value->mutex.unlock();
		}
		registeredGuid = false;
	}
}

// Inferred_004b3dd0.cpp (GuidItem::sub_004b3dd0) also calls this->~GuidItem() on the live instance; its browser
// staging patch routes that call here for the same vptr reason (canonical util/GuidItem.h has no unregisterGuid).
void rbxGuidItemUnregister(RBX::GuidItem<RBX::Instance>* item) { item->unregisterGuid(); }
