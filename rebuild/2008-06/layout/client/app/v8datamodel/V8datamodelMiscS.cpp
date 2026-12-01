// INFERRED: RBX::Reflection::EnumPropDescriptor::sub_005ed830 (placeholder name for 005ed830 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/reflection.h"
#include "v8datamodel/PartInstance.h"

namespace RBX {
namespace Reflection {

template<>
bool EnumPropDescriptor<PartInstance, SurfaceType>::sub_005ed830(DescribedBase* instance, int intValue) const
{
	const EnumDesc<SurfaceType>& desc = EnumDesc<SurfaceType>::singleton();
	if (desc.isValue(intValue)) {
		this->setValue(instance, SurfaceType(intValue));
		return true;
	}
	return false;
}

}
}

// INFERRED: RBX::Reflection::EnumPropDescriptor::sub_005ee210 (placeholder name for 005ee210 from the identity tier; body byte-proved against the native headers by the placeholder lane)

namespace RBX {
namespace Reflection {

template<>
std::string EnumPropDescriptor<PartInstance, SurfaceType>::sub_005ee210(const DescribedBase* instance) const
{
	SurfaceType value = SurfaceType(0);
	value = this->getValue(instance);
	const EnumDesc<SurfaceType>& desc = EnumDesc<SurfaceType>::singleton();
	return desc.convertToString(value);
}

}
}

// INFERRED: RBX::Reflection::EnumPropDescriptor::sub_005ee860 (placeholder name for 005ee860 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/EnumConverter.h"

namespace RBX {
namespace Reflection {

template<>
bool EnumPropDescriptor<PartInstance, SurfaceType>::sub_005ee860(DescribedBase* instance, const Name& name) const
{
	SurfaceType value;
	if (EnumDesc<SurfaceType>::singleton().convertToValue(name, value))
	{
		getset->setValue(instance, value);
		return true;
	}
	return false;
}

}
}

// INFERRED: RBX::Reflection::EnumPropDescriptor::sub_005eebd0 (placeholder name for 005eebd0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "CRenderSettings.h"
#include "v8datamodel/GameSettings.h"

namespace RBX {
namespace Reflection {

template<>
std::string EnumPropDescriptor<GameSettings, CRenderSettings::AASamples>::sub_005eebd0(const DescribedBase* instance) const
{
	CRenderSettings::AASamples value = CRenderSettings::AASamples(0);
	value = this->getValue(instance);
	const EnumDesc<CRenderSettings::AASamples>& desc = EnumDesc<CRenderSettings::AASamples>::singleton();
	return desc.convertToString(value);
}

}
}

// 005c3da0 ??$create@VObjectValue@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VObjectValue@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Value.h"
#include "util/Object.h"

template boost::shared_ptr<RBX::ObjectValue> RBX::Creatable<RBX::Instance>::create<RBX::ObjectValue>();

// 00490580 ?create@Creator@?$FactoryProduct@VTimerService@RBX@@VInstance@2@$1?sTimerService@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/TimerService.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::TimerService, RBX::Instance, RBX::sTimerService>::Creator::create() const;

#include "v8datamodel/Sky.h"

// INFERRED: accessor names getSkyboxRt/setSkyboxRt (property name is "SkyboxRt"); the previous getSkyRt/setSkyRt did not exist in Sky.h.
// INFERRED: constructor arguments; the atexit destructor does not depend on them.
namespace RBX {
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt("SkyboxRt", "Appearance", &Sky::skyRt, Reflection::PropertyDescriptor::STANDARD);
}

// 005fe440 (placeholder func_005fe440, 84 B): boost::function1<void, shared_ptr<Instance> >::assign_to for the Tool
// bind_t of boost::bind(&Tool::onEvent_*, this, _1) (onEvent_AddedBackend / onEvent_RemovedBackend / onEvent_HandleTouched,
// one bind type): has_empty_target 0060a2f0, the 0x18-byte functor copied to +8, stored vtable 00841990. Same
// pattern as FunctorInst_0042b8b0.cpp.
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include "v8datamodel/Tool.h"

typedef boost::_bi::bind_t<void,boost::_mfi::mf1<void,RBX::Tool,boost::shared_ptr<RBX::Instance> >,boost::_bi::list2<boost::_bi::value<RBX::Tool *>,boost::arg<1> > > F;
// The slot constructor (callers connectTouchEvent / upTo_InCharacter / upTo_HasTorso) emits the assign_to of
// function1<void, shared_ptr<Instance>, std::allocator<void> > as its callee; that reference tells 005fe440 from its
// byte-identical twins 005a2860 / 005b17d0.
template boost::slot<boost::function<void (boost::shared_ptr<RBX::Instance>), std::allocator<void> > >::slot(const F&);
