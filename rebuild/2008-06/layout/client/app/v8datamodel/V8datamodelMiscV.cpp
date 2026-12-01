extern "C" char g_005ed690[];
extern "C" char g_0097b120[];
// INFERRED: layout from analog; self+0x1c is a getset object with vtable slot 3 (setValue).
struct Local_005ee970_Desc {
    bool __thiscall convertToValue(const void* name, int* out) const;
};

struct Local_005ee970_GetSet {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void setValue(void* instance, const int* value);
};

struct Local_005ee970_Self {
    char pad[0x1c];
    Local_005ee970_GetSet* getset;
};

extern "C" void __cdecl fn_00557330(void* a, void* b);
extern "C" Local_005ee970_Desc* __cdecl fn_005ed630();

extern "C" bool __fastcall fn_005ee970(Local_005ee970_Self* self, int unusedEdx, void* instance, const void* name)
{
    fn_00557330((void*)(unsigned)g_005ed690, (void*)(unsigned)g_0097b120);
    Local_005ee970_Desc* desc = fn_005ed630();
    int value;
    if (desc->convertToValue(name, &value)) {
        self->getset->setValue(instance, &value);
        return true;
    }
    return false;
}

#include "v8datamodel/Sky.h"

// INFERRED: This definition generates the dynamic atexit destructor.
// Relocation targets remain unverified.
RBX::Reflection::BoundProp<RBX::TextureId, 1> RBX::Sky::prop_SkyRt(
    "SkyboxRt", "Appearance", &RBX::Sky::skyRt,
    RBX::Reflection::PropertyDescriptor::STANDARD);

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

