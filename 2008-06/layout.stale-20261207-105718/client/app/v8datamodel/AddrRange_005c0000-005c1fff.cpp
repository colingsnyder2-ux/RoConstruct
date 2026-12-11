// INFERRED: sub_005c10c0 (placeholder name for 005c10c0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"
#include "v8datamodel/FlagStand.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c10c0()
{
	return Creatable<Instance>::create<FlagStand>();
}

}

// 005c10c0 ?create@Creator@?$FactoryProduct@VFlagStand@RBX@@VPartInstance@2@$1?sFlagStand@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject@R: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/PartInstance.h"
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::FlagStand, RBX::PartInstance, RBX::sFlagStand>::Creator::create() const;

// INFERRED: sub_005c1cf0 (placeholder name for 005c1cf0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "V8DataModel/JointInstance.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c1cf0()
{
    return Creatable<Instance>::create<Glue>();
}

}
