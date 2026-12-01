// =============================================================================
// Instance__NotifierRaiseTemplates2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/Instance__NotifierRaiseTemplates2008.cpp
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

#include "v8tree/InstanceEvents.h"
#include "v8tree/Service.h"
#include "AppUnit558_2008/InstanceDescendantRemoving2008.h"

namespace RBX
{
	// INFERRED: v8tree/Instance.h only forward-declares ChildRemoved; 00557b20 is byte-identical to the ChildAdded raise, so
	struct ChildRemoved
	{
		boost::shared_ptr<Instance> child;
		ChildRemoved(const ChildRemoved& other) : child(other.child) {}
	};

	ChildAdded::ChildAdded(const ChildAdded& other) : child(other.child) {}
	ServiceRemoving::ServiceRemoving(const ServiceRemoving& other) : service(other.service) {}
	ServiceAdded::ServiceAdded(const ServiceAdded& other) : service(other.service) {}

	template void Notifier<Instance, ChildAdded>::raise(ChildAdded, Listener<Instance, ChildAdded>*) const;
	template void Notifier<Instance, ChildRemoved>::raise(ChildRemoved, Listener<Instance, ChildRemoved>*) const;
	template void Notifier<Instance, DescendantRemoving>::raise(DescendantRemoving, Listener<Instance, DescendantRemoving>*) const;
	template void Notifier<ServiceProvider, ServiceRemoving>::raise(ServiceRemoving, Listener<ServiceProvider, ServiceRemoving>*) const;

	template void Notifier<Instance, ChildAdded>::raise(ChildAdded) const throw();             // 005584c0
	template void Notifier<Instance, ChildRemoved>::raise(ChildRemoved) const throw();         // 00558590
	template void Notifier<ServiceProvider, ServiceAdded>::raise(ServiceAdded) const throw(); // 005728f0
}
