extern "C" char g_0097b11c[];
// INFERRED: Local_005ee860 stands in for the unnamed owner class; member at +0x1c is an object with a vtable whose slot 3 (+0xc) is the setter.
struct Local_005ee860_Setter {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void set(const void* object, const int* value);
};

struct Local_005ee860 {
    unsigned char pad[0x1c];
    Local_005ee860_Setter* access;
};

// INFERRED: fn_005ed300 is a true __thiscall member (ecx only, no edx setup in caller).
struct Local_005ee860_Table {
    bool fn_005ed300(const void* name, int* out);
};

extern "C" void __cdecl fn_00557330(void (__cdecl*)(), long*);
extern "C" void __cdecl fn_005ed620();
extern "C" Local_005ee860_Table* __cdecl fn_005ed5c0();

extern "C" bool __fastcall fn_005ee860(Local_005ee860* self, int unusedEdx, const void* object, const void* name)
{
    int value;
    fn_00557330(fn_005ed620, reinterpret_cast<long*>(g_0097b11c));
    Local_005ee860_Table* table = fn_005ed5c0();
    if (table->fn_005ed300(name, &value)) {
        self->access->set(object, &value);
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

// 006004d0 ?deactivate@Tool@RBX@@QAEXXZ: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "v8datamodel/Tool.h"

void RBX::Tool::deactivate()
{
    return setFrontendActivationState(frontendActivationState + (frontendActivationState + 1) % 2 + 1);
}

