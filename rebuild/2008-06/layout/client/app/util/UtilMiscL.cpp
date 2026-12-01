// INFERRED: sub_004b2df0 (placeholder name for 004b2df0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"
#include "v8datamodel/JointInstance.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004b2df0()
{
	return Creatable<Instance>::create<Glue>();
}

}

// INFERRED: sub_00408f50 (placeholder name for 00408f50 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "CRenderSettings.h"
#include "v8tree/Instance.h"
#include "util/Object.h"
#include "boost/shared_ptr.hpp"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00408f50()
{
	return Creatable<Instance>::create<CRenderSettings>();
}

}

// INFERRED: sub_004b3060 (placeholder name for 004b3060 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "V8DataModel/JointInstance.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004b3060()
{
	return Creatable<Instance>::create<Glue>();
}

}

// INFERRED: sub_005c0be0 (placeholder name for 005c0be0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/DebrisService.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c0be0()
{
	return Creatable<Instance>::create<DebrisService>();
}

}

// INFERRED: sub_005c0e50 (placeholder name for 005c0e50 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Explosion.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c0e50()
{
	return Creatable<Instance>::create<Explosion>();
}

}

// INFERRED: sub_005c1330 (placeholder name for 005c1330 from the identity tier; body byte-proved against the native headers by the placeholder lane)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c1330()
{
	return Creatable<Instance>::create<DebrisService>();
}

}

// INFERRED: sub_005c3e20 (placeholder name for 005c3e20 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/Teams.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c3e20()
{
	return Creatable<Instance>::create<Teams>();
}

}

// 00406020 ?create@Creator@?$FactoryProduct@VRunService@RBX@@VInstance@2@$1?sRunService@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject@RBX: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "util/RunStateOwner.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::RunService, RBX::Instance, RBX::sRunService>::Creator::create() const;

// 0040d290 ??$create@VDHTMLWindowService@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VDHTMLWindowService@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "AppLeaves2008/DHTMLWindowService2008.h"

template boost::shared_ptr<DHTMLWindowService> RBX::Creatable<RBX::Instance>::create<DHTMLWindowService>();
