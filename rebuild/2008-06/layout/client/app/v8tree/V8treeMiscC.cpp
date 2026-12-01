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

// 2008-06 subchat_2 recoveries (inactive). 00578790: Instance "ChildAdded"-style signal ctor.
#include "v8tree/Instance.h"
#include "reflection/signal.h"

template RBX::Reflection::SignalDesc<RBX::Instance, void(boost::shared_ptr<RBX::Instance>, const RBX::Reflection::PropertyDescriptor*)>::SignalDesc(const char*, const char*, const char*);

// 0040d8a0 ?create@Creator@?$FactoryProduct@VAuthoringSettings@@VItem@GlobalSettings@RBX@@$1?sAuthoringSettings@@3PADA@RBX@@UBE?AV?: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "AuthoringSettings.h"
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<AuthoringSettings, RBX::GlobalSettings::Item, sAuthoringSettings>::Creator::create() const;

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

// 2008-06 native rows of the application range 00404000..00408000 (inactive): Roblox template instances that the
// ATL COM unit of CApp (00405da0..0040995f) emits. Verified by tests/record_native_app_unit404.py (document-swap
// flags, VS2008 RTM 21022). Only committed native headers are included, read-only; no declaration is added.
#include "v8datamodel/DebugSettings.h"

namespace RBX
{
	// 00407be0: GlobalSettingsItem<DebugSettings>::singleton. Same body as the GameSettings instance 0044bee0
	// (native-classes/GameSettings.cpp): lock GlobalSettings::mutex (do_lock 00563090 / do_unlock 005630e0 on
	// 00974aa0), test sing (0096c318), create the item through Creatable<Instance>::create<DebugSettings> (00407820)
	// and parent it to GlobalSettings::singleton() (005690f0) with setParent (0055a8f0).
	template<typename Class, const char* ClassName>
	Class& GlobalSettingsItem<Class, ClassName>::singleton()
	{
		boost::recursive_mutex::scoped_lock lock(GlobalSettings::mutex);
		if (!sing)
		{
			boost::shared_ptr<Class> item = Creatable<Instance>::create<Class>();
			item->setParent(GlobalSettings::singleton().get());
		}
		return *static_cast<Class*>(sing);
	}
}

template RBX::DebugSettings& RBX::GlobalSettingsItem<RBX::DebugSettings, RBX::sDebugSettings>::singleton();

// 00405da0: AbstractFactoryProduct<Instance>::getCreators (util/Object.h inline body; the function-local map
// 0096c2b4 with guard bit 0096c2d4, the _Tree constructor 00446110 and the atexit 006a17af of its destructor 007fa0a0).
template std::map<const RBX::Name*, const RBX::ICreator*>& RBX::AbstractFactoryProduct<RBX::Instance>::getCreators();

// INFERRED: 0056ab90 = signal empty() on the signal1 at SignalInstance+0x10; 006390a0 = signal1::operator()(event*, descriptor*)
extern "C" char __fastcall fn_0056ab90(void* signal, int unusedEdx);
extern "C" void __fastcall fn_006390a0(void* signal, int unusedEdx, void* event, const void* descriptor);

namespace RBX {

// INFERRED: PropertyChanged is only forward-declared in the headers; layout from the 8-byte stack local
// {descriptor, source} built at 0040db1d..0040db1f.
struct PropertyChanged {
    const Reflection::PropertyDescriptor* descriptor;
    const Reflection::SignalSource* source;
};

// findSignalInstance is protected; reach it through a derived class.
struct SignalFinder : Reflection::SignalDescriptor {
    static Reflection::SignalInstance* find(const Reflection::SignalDescriptor& d, const Reflection::SignalSource* s)
    {
        return (d.*(&SignalFinder::findSignalInstance))(s);
    }
};

// 0040db00
void Instance::raisePropertyChanged(const Reflection::PropertyDescriptor& descriptor)
{
    const Reflection::SignalSource* source =
        this ? reinterpret_cast<const Reflection::SignalSource*>(reinterpret_cast<const char*>(this) + 0x14) : 0;
    PropertyChanged event;
    event.descriptor = &descriptor;
    event.source = source;
    Notifier<Instance, PropertyChanged>::raise(event);

    Reflection::SignalInstance* signal = SignalFinder::find(event_itemChanged, source);
    if (signal && !fn_0056ab90(reinterpret_cast<char*>(signal) + 0x10, 0)) {
        signal = SignalFinder::find(event_itemChanged, source);
        if (signal)
            fn_006390a0(reinterpret_cast<char*>(signal) + 0x10, 0, &event, &descriptor);
    }

    // INFERRED: virtual slot 0x3c on the object at +0x104 is onChildChanged(Instance*, const PropertyChanged&)
    if (parent)
        parent->onChildChanged(this, event);
}
}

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
