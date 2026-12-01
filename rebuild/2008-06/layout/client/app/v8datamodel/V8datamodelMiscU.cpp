// 007052e0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Hopper.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sLegacyHopperService>();

// 005c4710: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/AppUnit5BC_2008Visit.cpp"

// INFERRED: 005c4710 is a 5-byte jump to RBX::FactoryProduct<class RBX::Visit,class RBX::Instance,RBX::sVisit>::~FactoryProduct<class RBX::Visit,class RBX::Instance,RBX::sVisit>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_005c4710 : RBX::FactoryProduct<class RBX::Visit,class RBX::Instance,RBX::sVisit> { ~Thunk_005c4710(); };
Thunk_005c4710::~Thunk_005c4710() {}

// 00452950 ?create@Creator@?$FactoryProduct@VVisit@RBX@@VInstance@2@$1?sVisit@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boost@@: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Visit.h"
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Visit, RBX::Instance, RBX::sVisit>::Creator::create() const;

// 005c4f80: explicit instantiation of the class the body at 005c4f80 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <string>
#include "reflection/Metadata.h"
#include "reflection/reflection.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Visit,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > __cdecl(void),0>;

// INFERRED: sub_005a2330 (placeholder name for 005a2330 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/Workspace.h"
#include "v8datamodel/PartInstance.h"

namespace RBX {

template<int N>
void __cdecl wrapper(Instance* instance);

template<int N>
void __cdecl wrapper(Instance* instance)
{
	if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
		part->destroyJoints();
	else
		instance->for_eachChild(&wrapper<N>);
}

void __cdecl sub_005a2330(boost::shared_ptr<Instance> instance)
{
	Instance* raw = instance.get();
	PartInstance* part = dynamic_cast<PartInstance*>(raw);
	if (part)
		part->destroyJoints();
	else
		raw->for_eachChild(&wrapper<1>);
}

}

// 005a3cb0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/Camera.h"

namespace boost {

template<class Target, class Source>
Target polymorphic_cast(Source* x)
{
	Target tmp = dynamic_cast<Target>(x);
	if (tmp == 0)
		throw std::bad_cast("bad cast");
	return tmp;
}

template RBX::Camera* polymorphic_cast<RBX::Camera*, RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase*);

}
