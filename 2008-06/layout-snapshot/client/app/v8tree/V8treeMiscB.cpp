// 005599d0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "boost/cast.hpp"
#include "v8tree/Instance.h"

template RBX::Instance* __cdecl boost::polymorphic_cast<RBX::Instance*, RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase*);

// 2008-06 native Notifier<Class, Event>::raise(Event, Listener*) const instances of Instance and ServiceProvider (inactive):
// the try { listener->onEvent((Class*)this, event) } catch (std::exception&) body of util/Events.h (read-only), with the
// by-value event copied inline.
//   Notifier<Instance, ChildAdded>        00557a00 (event: shared_ptr<Instance>, v8tree/InstanceEvents.h)
//   Notifier<Instance, ChildRemoved>      00557b20 (event layout equal to ChildAdded: the same 280-byte body)
//   Notifier<Instance, DescendantRemoving> 00557c40 (two shared_ptrs, AppUnit558_2008/InstanceDescendantRemoving2008.h)
//   Notifier<ServiceProvider, ServiceRemoving> 005727d0 (event: shared_ptr<Instance>, v8tree/Service.h)
// and the listener-loop raise(Event) const throw() overloads (RaiseRange over the listeners, inline event copy, no EH
// frame), 205 B each:
//   Notifier<Instance, ChildAdded>::raise(ChildAdded)           005584c0 (calls 00557a00)
//   Notifier<Instance, ChildRemoved>::raise(ChildRemoved)       00558590 (calls 00557b20)
//   Notifier<ServiceProvider, ServiceAdded>::raise(ServiceAdded) 005728f0 (registry name; calls the COMDAT-folded
//     listener raise 005727d0, which the registry names after ServiceRemoving)
#include "v8tree/InstanceEvents.h"
#include "v8tree/Service.h"
#include "AppUnit558_2008/InstanceDescendantRemoving2008.h"

namespace RBX
{
	// INFERRED: v8tree/Instance.h only forward-declares ChildRemoved; 00557b20 is byte-identical to the ChildAdded raise, so
	// the event is the same single shared_ptr<Instance>.
	struct ChildRemoved
	{
		boost::shared_ptr<Instance> child;
		ChildRemoved(const ChildRemoved& other) : child(other.child) {}
	};

	// The shared headers declare these copy constructors (004116f0 for ChildAdded) without a body; the raise bodies copy the
	// event inline, so the defaults are defined here.
	// dedup: RBX::ChildAdded::ChildAdded defined in fresh_NotifierRaiseTemplates2008.obj
	// dedup: RBX::ServiceRemoving::ServiceRemoving defined in fresh_NotifierRaiseTemplates2008.obj
	ServiceAdded::ServiceAdded(const ServiceAdded& other) : service(other.service) {}

	template void Notifier<Instance, ChildAdded>::raise(ChildAdded, Listener<Instance, ChildAdded>*) const;
	template void Notifier<Instance, ChildRemoved>::raise(ChildRemoved, Listener<Instance, ChildRemoved>*) const;
	template void Notifier<Instance, DescendantRemoving>::raise(DescendantRemoving, Listener<Instance, DescendantRemoving>*) const;
	template void Notifier<ServiceProvider, ServiceRemoving>::raise(ServiceRemoving, Listener<ServiceProvider, ServiceRemoving>*) const;

	template void Notifier<Instance, ChildAdded>::raise(ChildAdded) const throw();             // 005584c0
	template void Notifier<Instance, ChildRemoved>::raise(ChildRemoved) const throw();         // 00558590
	template void Notifier<ServiceProvider, ServiceAdded>::raise(ServiceAdded) const throw(); // 005728f0
}

// 0040dd60 ?create@Creator@?$FactoryProduct@VClass@Metadata@Reflection@RBX@@VItem@234@$1?sClass@234@3PADA@RBX@@UBE?AV?$shared_ptr@V: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "reflection/Metadata.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Reflection::Metadata::Class, RBX::Reflection::Metadata::Item, RBX::Reflection::Metadata::sClass>::Creator::create() const;

// 2008-06 BoundFuncDesc<_, _, 2> constructors at 00559cb0 (RBX::Instance) and 00579360 (RBX::DataModel).
// C2995 showed reflection/reflection.h already defines the constructor body, so this file must not redefine it.
// The constructors are emitted by explicitly instantiating the two descriptor classes.
#include "reflection/reflection.h"
#include "v8datamodel/DataModel.h"
#include <boost/shared_ptr.hpp>
#include <string>

namespace RBX
{
	namespace Reflection
	{
		template class BoundFuncDesc<RBX::Instance, boost::shared_ptr<RBX::Instance>(std::string, bool), 2>;
		template class BoundFuncDesc<RBX::DataModel, std::string(std::string, bool), 2>;
		// 00579990 execute (vtable 0083008c slot 1, RTTI .?AV?$BoundFuncDesc@VDataModel@RBX@@$$A6AXXZ$0A@@Reflection@RBX@@):
		// dynamic_cast<DataModel*> (type descriptor 0092e8a0) then the bound void() member call through +0x38/+0x3c.
		template class BoundFuncDesc<RBX::DataModel, void(), 0>;
	}
}

// Inactive native 2008-06 CRobloxModule (native-headers/AppLeaves2008/RobloxModule2008.h).
#include "AppLeaves2008/RobloxModule2008.h"

CRobloxModule _AtlModule;   // 0096dbb4: dynamic initializer 007ef7d0, atexit destructor 007fae10

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class ATL::CAtlModuleT<ATL::CAtlMfcModule>;

// 004ca450: real name from the identity registry; body byte-proved against the native headers (named lane)

namespace boost {
namespace _bi {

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

// 00491da0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<void> (boost default) over the byte-identical [('ctor', 'function', 'fb')]
#include <vector>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>

typedef boost::_bi::bind_t<void,void (*)(boost::shared_ptr<RBX::Instance>,boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > >),boost::_bi::list2<boost::_bi::value<boost::shared_ptr<RBX::Instance> >,boost::_bi::value<boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > > > > > F;
template boost::slot<boost::function<void (), std::allocator<void> > >::slot(const F&);
