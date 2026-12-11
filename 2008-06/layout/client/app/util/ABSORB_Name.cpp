#include <cstddef>

namespace RBX {
namespace RenderBase {
// INFERRED: free function 00553f90 (AggregateChunk) used by 007f2bd0.
int AggregateChunk(const char* name, int size);
}
}

void func_007f2bd0()
{
    *(volatile int*)0x00973ec4 = RBX::RenderBase::AggregateChunk((const char*)0x0080f7cc, 0xbb8);
}

// 2008-06 native RBX::PhysicsService (inactive); evidence in native-headers/v8datamodel/PhysicsService.h.
// Unsplit/combined: includes onEvent bodies and service find/create (mew 5fe2214 integration, native-doc link).
#include "engine-world/v8world/World.h"
#include "v8datamodel/PhysicsService.h"
#include "v8datamodel/PartInstance.h"
#include "reflection/signal.h"
#include "v8tree/Service.h"
#include <boost/thread/once.hpp>

namespace RBX
{
	const char sPhysicsService[] = "PhysicsService"; // 0083f858

	// Template members the shared headers only declare.
	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className() { return Name::declare<N>(); }

	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::getClassName() const { return className(); }

	// Dynamic initializers 007f6e40, 007f6e60 (atexit 007ffa50 / 007ffa10 region).
	Reflection::SignalDesc<PhysicsService, void(boost::shared_ptr<Instance>)> PhysicsService::eventAdded("AssemblyAdded", "part");
	Reflection::SignalDesc<PhysicsService, void(boost::shared_ptr<Instance>)> PhysicsService::eventRemoved("AssemblyRemoved", "part");

	PhysicsService::~PhysicsService()
	{
	}

	void PhysicsService::onAdded(PartInstance* part)
	{
		eventAdded.fire(this, shared_from(part));
		// The named result keeps the original 0x18-byte frame (a discarded insert result uses 0x10).
		std::pair<std::set<PartInstance*>::iterator, bool> result = parts.insert(part);
	}

	void PhysicsService::onRemoved(PartInstance* part)
	{
		parts.erase(part);
		eventRemoved.fire(this, shared_from(part));
	}

	void PhysicsService::onEvent(const World* source, AssemblyPhysicsOn event)
	{
		onAdded(PartInstance::fromPrimitive(event.primitive));
	}

	void PhysicsService::onEvent(const World* source, AssemblyPhysicsOff event)
	{
		onRemoved(PartInstance::fromPrimitive(event.primitive));
	}

	// ServiceProvider find/create support (unsplit from PhysicsServiceFind/Allocation; pattern adapted)
	template<class Class> size_t ServiceProvider::doGetClassIndex() {
		static size_t index = newIndex();
		return index;
	}
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
	template<class Class> size_t ServiceProvider::getClassIndex() {
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}
	template<> PhysicsService* ServiceProvider::find<PhysicsService>() const {
		size_t index = getClassIndex<PhysicsService>();
		if (index + 1 > serviceArray.size()) {
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
		} else {
			PhysicsService* service = static_cast<PhysicsService*>(serviceArray[index].get());
			if (service) return service;
		}
		boost::shared_ptr<Instance> item = findServiceByClassName(PhysicsService::className());
		if (!item) return NULL;
		serviceArray[index] = item;
		return static_cast<PhysicsService*>(item.get());
	}
	template boost::shared_ptr<PhysicsService> Creatable<Instance>::create<PhysicsService>();
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::PartInstance *> >;
template class std::_Tree<std::_Tset_traits<RBX::PartInstance *,std::less<RBX::PartInstance *>,std::allocator<RBX::PartInstance *>,0> >;
template class std::allocator<RBX::PartInstance *>;
template class std::allocator<std::_Tree_nod<std::_Tset_traits<RBX::PartInstance *,std::less<RBX::PartInstance *>,std::allocator<RBX::PartInstance *>,0> >::_Node *>;
template class std::pair<std::_Tree<std::_Tset_traits<RBX::PartInstance *,std::less<RBX::PartInstance *>,std::allocator<RBX::PartInstance *>,0> >::iterator,std::_Tree<std::_Tset_traits<RBX::PartInstance *,std::less<RBX::PartInstance *>,std::allocator<RBX::PartInstance *>,0> >::iterator>;

// Name registrations emitted by this unit (bytes and sX relocation identity proven against the 2008-06 client).
template void RBX::Name::callDoDeclare<RBX::sPhysicsService>();

#include "util/Name.h"

// INFERRED: the callee at 0x00401a00 is unnamed, so it is declared with the fn_ convention.
// The target is a tail jump to it, which is probably the inlined doDeclare body.
extern "C" void fn_00401a00();

namespace RBX {

// INFERRED: sRunService is declared as `extern char* sRunService`, matching the mangled template argument.
extern char* sRunService;

// INFERRED: Name::callDoDeclare is assumed to be declared in the header as a private static template member.
template<>
void Name::callDoDeclare<&sRunService>()
{
    fn_00401a00();
}

}

#include "util/Debug.h"

// intentionally outside of the RBX namespace
boost::once_flag flag = BOOST_ONCE_INIT;

boost::mutex& moo2()
{
	static boost::mutex mutex2;
	return mutex2;
}

void initMoo()
{
	moo2();
}

static const RBX::Name* nullName;
static void initNullName()
{
    nullName = &RBX::Name::declare("", 0);
}

namespace RBX
{
	// seems to be inlined
	boost::mutex& Name::mutex()
	{
		boost::call_once(initMoo, flag);
		return moo2();
	}

	std::map<int, Name*>& Name::dictionary()
	{
		static std::map<int, Name*> d;
		return d;
	}

	Name::NamMap& Name::namMap()
	{
		static NamMap n;
		return n;
	}

	const Name& Name::getNullName()
	{
        static boost::once_flag nullNameFlag = BOOST_ONCE_INIT;
        boost::call_once(initNullName, nullNameFlag);
        return *nullName;
    }

	const Name& Name::declare(const char* sName, int dictionaryIndex)
	{
		if (!sName)
		{
			return getNullName();
		}

		boost::mutex::scoped_lock scoped_lock(mutex());

		NamMap::iterator iter = namMap().find(std::string(sName));
		if (iter != namMap().end())
		{
			if (dictionaryIndex != -1)
			{
				iter->second->dictionaryIndex = dictionaryIndex;
				dictionary()[dictionaryIndex] = iter->second;
			}
			return *iter->second;
		}
		else
		{
			Name* name = new Name(sName, dictionaryIndex);
			namMap()[sName] = name;
			dictionary()[dictionaryIndex] = name;
			return *name;
		}
	}

	const Name& Name::lookup(const std::string& sName)
	{
		                            ;
		boost::mutex::scoped_lock scoped_lock(mutex());

		NamMap::iterator iter = namMap().find(sName);
		if (iter != namMap().end())
		{
			return *iter->second;
		}
		else
		{
			return getNullName();
		}
	}

	const Name& Name::lookup(const char* sName)
	{
		if (!sName)
		{
			return getNullName();
		}

		return lookup(std::string(sName));
	}
}

// 2008-06 native ServiceProvider / Creatable template instances for Stats::StatsService in the CRobloxReportView unit
// (application range 00454000..00460000, inactive). Verified by tests/record_native_app_unit454_2008.py. All headers
// are read-only here.
//
// The rows lie in the COMDAT run of the CRobloxReportView unit (vtable 0081888c), whose setDataModel 00458700 calls
// dataModel->create<Stats::StatsService>():
//   * ServiceProvider::doGetClassIndex<StatsService>() 00455ea0 (91 B, `static size_t index = newIndex()`, newIndex
//     00572690) and callDoGetClassIndex<StatsService>() 00456400 (5 B, a tail jump);
//   * ServiceProvider::find<StatsService>() const 00457b60 (320 B): getClassIndex (call_once 00557330 on 00456400),
//     serviceArray (+0x190) resize / lookup, findServiceByClassName(className()) 00572a90, the serviceArray store;
//   * ServiceProvider::create<StatsService>() const 00458610 (228 B): find, else Creatable<Instance>::create, the
//     serviceArray store and setParent(this) 0055a8f0;
//   * Creatable<Instance>::create<StatsService>() 00458590 (120 B: malloc 0x130, StatsService() 00458520) and
//     shared_ptr<StatsService>(StatsService*, Creatable<Instance>::Deleter) 00456f10 (171 B).
// v8tree/Service.h and util/Object.h declare these templates without bodies; the definitions below are the ones
// AppUnit48C_2008Services.cpp uses.
#include "stats/Stats.h"

namespace RBX
{
	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className() { return Name::declare<N>(); }

	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template<class Class> void ServiceProvider::callDoGetClassIndex() { doGetClassIndex<Class>(); }
	template<class Class> size_t ServiceProvider::getClassIndex()
	{
		static boost::once_flag flag = BOOST_ONCE_INIT;
		boost::call_once(&callDoGetClassIndex<Class>, flag);
		return doGetClassIndex<Class>();
	}

	template<class Class> Class* ServiceProvider::find() const
	{
		size_t index = getClassIndex<Class>();
		Class* service;
		if (index + 1 > serviceArray.size())
		{
			serviceArray.resize(index + 1, boost::shared_ptr<Instance>());
			service = NULL;
		}
		else
		{
			service = static_cast<Class*>(serviceArray[index].get());
			if (service != NULL)
				return service;
		}
		boost::shared_ptr<Instance> item = findServiceByClassName(Class::className());
		if (!item)
			return NULL;
		service = static_cast<Class*>(item.get());
		serviceArray[index] = item;
		return service;
	}

	template<class Class> Class* ServiceProvider::create() const
	{
		Class* service = find<Class>();
		if (service == NULL)
		{
			boost::shared_ptr<Class> value = Creatable<Instance>::create<Class>();
			service = value.get();
			size_t index = getClassIndex<Class>();
			serviceArray[index] = value;
			service->setParent(const_cast<ServiceProvider*>(this));
		}
		return service;
	}

	template Stats::StatsService* ServiceProvider::find<Stats::StatsService>() const;
	template Stats::StatsService* ServiceProvider::create<Stats::StatsService>() const;
}

// boost::shared_dynamic_cast<Stats::Item>(const shared_ptr<Instance>&) 00456ee0 (37 B) and the shared_ptr<Stats::Item>
// dynamic_cast_tag constructor 00456360 (142 B: __RTDynamicCast Instance 0092907c -> Stats::Item 009320f4, the
// shared_count copy, and the reset through shared_count::operator= 004025b0 when the cast fails); both callers of
// 00456ee0 are the report view's ChildAdded / ChildRemoved handlers 004582f0 / 004581a0 in this unit.
template boost::shared_ptr<RBX::Stats::Item> boost::shared_dynamic_cast<RBX::Stats::Item, RBX::Instance>(
	const boost::shared_ptr<RBX::Instance>&);

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<RBX::Stats::Item>;
template class boost::shared_ptr<RBX::Stats::StatsService>;

#include "v8datamodel/DataModel.h"

namespace RBX {
char sDataModel[] = "DataModel";
}

// Name registrations emitted by this unit (bytes and sX relocation identity proven against the 2008-06 client).
template void RBX::Name::callDoDeclare<RBX::sDataModel>();

// 00553970: translated from its byte-exact mined analog against the 2007 rbxgs donor headers (donor_translate.py); byte-proved standalone
#include <boost/thread/mutex.hpp>

boost::mutex& __cdecl moo2(void);

void __cdecl initMoo(void)
{
    moo2();
}

#include "reflection/Metadata.h"

namespace RBX {
template<> const Name& NonFactoryProduct<Instance, Reflection::Metadata::sItem>::getClassName() const
{
    return Name::declare<Reflection::Metadata::sItem>();
}
namespace Reflection { namespace Metadata {
Item::Item() : unknown_130(true), unknown_131(false), unknown_132(false) {}
}}}

// Extracted from accepted/App/util/Name.cpp; select only one provider.
static const RBX::Name* nullName;
static void initNullName() {
    nullName = &RBX::Name::declare("", 0);
}

namespace RBX {
const Name& Name::getNullName() {
    static boost::once_flag nullNameFlag = BOOST_ONCE_INIT;
    boost::call_once(initNullName, nullNameFlag);
    return *nullName;
}
}

// 0040d5e0 ?create@Creator@?$FactoryProduct@VClasses@Metadata@Reflection@RBX@@VInstance@4@$1?sClasses@234@3PADA@RBX@@UBE?AV?$shared: explicit template instantiation (template_instances.py, byte-proved standalone)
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Reflection::Metadata::Classes, RBX::Instance, RBX::Reflection::Metadata::sClasses>::Creator::create() const;

// 2008-06 subchat_2 recoveries (inactive, PARKED at 82%: 317 B vs target 322 B; the target keeps element in edi and the
// value sub-object (element+0x10) in ebx with instance in ebp, this build folds the +0x10 into edi. Rejected: header body
// via EnumDesc::singleton() (50%), hoisting `val` to function scope (unchanged).) 00565970: EnumPropDescriptor<CRenderSettings, AASamples>::readValue, the
// generic body from reflection/reflection.h (isXsiNil / string enum lookup / int fallback).
#include "CRenderSettings.h"
#include "reflection/reflection.h"
#include "reflection/property.h"
#include "reflection/enumconverter.h"
#include "v8xml/XmlElement.h"

// INFERRED: the 2008 client's body looks the enum up through enumDescPtr (+0x20) with Name::lookup(const char*) 00554290
// (the header's generic body goes through EnumDesc<Enum>::singleton() and Name::lookup(std::string)).
namespace RBX { namespace Reflection {
template<>
void EnumPropDescriptor<CRenderSettings, CRenderSettings::AASamples>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	CRenderSettings::AASamples val;
	if (!element->isXsiNil())
	{
		if (element->isValueType<std::string>())
		{
			std::string text;
			if (element->getValue(text))
			{
				if (static_cast<const EnumDesc<CRenderSettings::AASamples>*>(enumDescPtr)->convertToValue(Name::lookup(text.c_str()), val))
				{
					setValue(instance, val);
					return;
				}

				if (text.size() == 0)
				{
					if (setIndexValue(instance, 0))
						return;
				}
			}
		}

		int value;
		if (element->getValue(value))
			setValue(instance, (CRenderSettings::AASamples) value);
	}
}
} }

template class RBX::Reflection::EnumPropDescriptor<CRenderSettings, CRenderSettings::AASamples>;

struct Local_00401ab0_Iface {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
};

struct Local_00401ab0 {
    unsigned long field00;
    unsigned long field04;
    unsigned long field08;
    unsigned long field0C;
    unsigned long field10;
    unsigned long field14;
    unsigned long field18;
    unsigned long field1C;
    unsigned long field20;
};

// Callees take only ecx (original thiscall never sets edx), so declare one-arg fastcall.
extern "C" void __fastcall fn_0046b740(Local_00401ab0* self);
extern "C" void __fastcall fn_0046a9b0(Local_00401ab0* self);
extern Local_00401ab0_Iface* g_0096c268;

extern "C" void __fastcall fn_00401ab0(Local_00401ab0* self, int unusedEdx)
{
    self->field00 = 0x0080AE6C;
    self->field04 = 0x0080AE58;
    self->field08 = 0x0080AE40;
    self->field10 = 0x0080AE24;
    self->field18 = 0x0080AE18;
    self->field1C = 0x0080AE0C;
    self->field20 = 0xC0000001;
    fn_0046b740(self);
    g_0096c268->slot2();
    fn_0046a9b0(self);
}

// 0042d180: ServiceProvider::callDoGetClassIndex<RBX::ScriptContext>, a 5-byte jump to 0042d030. The functions that pass this thunk to call_once then declare the class name "ScriptContext", the name of RBX::ScriptContext (thunk_lane.py, no model)
#include "../../../../native-classes/ServiceProvider.cpp"
#include "script/ScriptContext.h"

template void RBX::ServiceProvider::callDoGetClassIndex<RBX::ScriptContext>();

// 0057a870: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<void> (signal path: caller 0057a900) over the byte-identical [('ctor', 'functionN', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "v8tree/Instance.h"

typedef RBX::Reflection::SignalDescImpl<2,void (boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *)>::GenericSlotAdapter F;
template boost::slot<boost::function<void (boost::shared_ptr<RBX::Instance>, RBX::Reflection::PropertyDescriptor const *), std::allocator<void> > >::slot(const F&);      // emits the functionN constructor at 0057a870 as its callee

// INFERRED: RBX::Network::RoundRobinPhysicsSender::sub_004cb3c0 (placeholder name for 004cb3c0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "Network/PhysicsReplication.h"

RakNet::BitStream* RBX::Network::RoundRobinPhysicsSender::sub_004cb3c0(RakNet::BitStream* result, RoundRobinPhysicsSender* owner)
{
    volatile int state;
    state = 0;
    owner->sendPhysicsData(*result, reinterpret_cast<const Assembly*>(this));
    return result;
}

namespace RBX { namespace Reflection { namespace Metadata {
char sClasses[] = "ReflectionMetadataClasses";
char sItem[] = "ReflectionMetadataItem";
char sClass[] = "ReflectionMetadataClass";
char sMember[] = "ReflectionMetadataMember";
char sProperties[] = "ReflectionMetadataProperties";
char sFunctions[] = "ReflectionMetadataFunctions";
char sEvents[] = "ReflectionMetadataEvents";
}}}

// Name registrations emitted by this unit (bytes and sX relocation identity proven against the 2008-06 client).
template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sClass>();
template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sItem>();
