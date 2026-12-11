// 0041c3e0 ??0?$BoundFuncDesc@VRunService@RBX@@$$A6AXXZ$0A@@Reflection@RBX@@QAE@P8RunService@2@AEXXZPBDW4Security@Functio: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "reflection/reflection.h"
#include "util/RunStateOwner.h"
#include "reflection/function.h"
#include "util/Object.h"

template class RBX::Reflection::BoundFuncDesc<RBX::RunService,void __cdecl(void),0>;

// 0041cda0 ??$create@VFunctions@Metadata@Reflection@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VFunctions@Metadata@Re: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "reflection/Metadata.h"

template boost::shared_ptr<RBX::Reflection::Metadata::Functions> RBX::Creatable<RBX::Instance>::create<RBX::Reflection::Metadata::Functions>();

// 0041ceb0 ?create@Creator@?$FactoryProduct@VDHTMLWindowService@@VInstance@RBX@@$1?sDHTMLWindowService@@3PADA@RBX@@UBE?AV?$shared_p: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "AppLeaves2008/DHTMLWindowService2008.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<DHTMLWindowService, RBX::Instance, sDHTMLWindowService>::Creator::create() const;

// INFERRED: sub_005802b0 (placeholder name for 005802b0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"
#include "v8datamodel/Feature.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005802b0()
{
	return Creatable<Instance>::create<Hole>();
}

}

// INFERRED: sub_00580520 (placeholder name for 00580520 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8tree/Instance.h"
#include "boost/shared_ptr.hpp"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00580520()
{
	return Creatable<Instance>::create<VelocityMotor>();
}

}

// INFERRED: sub_005c1f60 (placeholder name for 005c1f60 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "script/Script.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c1f60()
{
	return Creatable<Instance>::create<Script>();
}

}

// INFERRED: sub_005c2440 (placeholder name for 005c2440 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/BodyMovers.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c2440()
{
	return Creatable<Instance>::create<BodyPosition>();
}

}

// INFERRED: sub_005c26b0 (placeholder name for 005c26b0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c26b0()
{
	return Creatable<Instance>::create<BodyPosition>();
}

}
