// =============================================================================
// OneBuildGuidRegister.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/OneBuildGuidRegister.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8tree/Instance.h"
#include "util/GuidRegistry.h"
#include <boost/thread/once.hpp>
namespace RBX
{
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

struct Guid;
bool lookup(const Guid& key, unsigned int* result)
{
	return RBX::GuidItem<RBX::Instance>::sub_0049ba80(
		reinterpret_cast<const RBX::Guid::Data&>(key),
		*reinterpret_cast<RBX::Instance**>(result));
}
