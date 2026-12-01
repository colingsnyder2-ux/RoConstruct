// INFERRED: sub_005a1910 (placeholder name for 005a1910 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8tree/Instance.h"
#include "v8datamodel/PartInstance.h"
#include "V8DataModel/PartInstance.h"

void __cdecl sub_005a1910(RBX::Instance* instance)
{
    if (RBX::PartInstance* part = dynamic_cast<RBX::PartInstance*>(instance))
        part->join();
    else
        instance->for_eachChild(&sub_005a1910);
}

// INFERRED: sub_005a2330 (placeholder name for 005a2330 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/Workspace.h"
#include "util/Name.h"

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
