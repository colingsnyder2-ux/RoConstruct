// =============================================================================
// ServiceEvents_copyCtors.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ServiceEvents_copyCtors.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "boost/cast.hpp"
#include "v8tree/Instance.h"

#include "v8tree/InstanceEvents.h"
#include "v8tree/Service.h"
#include "AppUnit558_2008/InstanceDescendantRemoving2008.h"
#include "reflection/Metadata.h"
#include "util/Object.h"
#include "reflection/reflection.h"
#include "v8datamodel/DataModel.h"
#include <boost/shared_ptr.hpp>
#include <string>
#include "AppLeaves2008/RobloxModule2008.h"
#include <vector>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>

namespace RBX
{
	// INFERRED: v8tree/Instance.h only forward-declares ChildRemoved; 00557b20 is byte-identical to the ChildAdded raise, so
	struct ChildRemoved
	{
		boost::shared_ptr<Instance> child;
		ChildRemoved(const ChildRemoved& other) : child(other.child) {}
	};

	inline ChildAdded::ChildAdded(const ChildAdded& other) : child(other.child) {}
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

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

namespace RBX
{
	namespace Reflection
	{
		template class BoundFuncDesc<RBX::Instance, boost::shared_ptr<RBX::Instance>(std::string, bool), 2>;
		template class BoundFuncDesc<RBX::DataModel, std::string(std::string, bool), 2>;
		template class BoundFuncDesc<RBX::DataModel, void(), 0>;
	}
}

CRobloxModule _AtlModule;   // 0096dbb4: dynamic initializer 007ef7d0, atexit destructor 007fae10

namespace boost
{
	namespace _bi
	{

		template boost::shared_ptr<const RBX::Instance>
			list1<boost::arg<1> >::operator()<
			boost::shared_ptr<const RBX::Instance>,
			boost::shared_ptr<RBX::Instance> (__cdecl*)(RBX::Instance*),
			list1<RBX::Instance*&> >(
			type<boost::shared_ptr<const RBX::Instance> >,
			boost::shared_ptr<RBX::Instance> (__cdecl*&)(RBX::Instance*),
			list1<RBX::Instance*&>&,
			long);

	}
}

// INFERRED: std::allocator<void> (boost default) over the byte-identical [('ctor', 'function', 'fb')]

typedef boost::_bi::bind_t<void,void (*)(boost::shared_ptr<RBX::Instance>,boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > >),boost::_bi::list2<boost::_bi::value<boost::shared_ptr<RBX::Instance> >,boost::_bi::value<boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > > > > > F;

template RBX::Instance* __cdecl boost::polymorphic_cast<RBX::Instance*,
	RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase*);
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Reflection::Metadata::Class,
	RBX::Reflection::Metadata::Item, RBX::Reflection::Metadata::sClass>::Creator::create() const;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class ATL::CAtlModuleT<ATL::CAtlMfcModule>;
template boost::slot<boost::function<void (), std::allocator<void> > >::slot(const F&);
