#include <boost/thread/once.hpp>   // 00557330 boost::call_once (Boostonce.cpp exact)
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

extern "C" Local_005ee970_Desc* __cdecl fn_005ed630();

extern "C" bool __fastcall fn_005ee970(Local_005ee970_Self* self, int unusedEdx, void* instance, const void* name)
{
    boost::call_once(reinterpret_cast<void (*)()>((void*)(unsigned)g_005ed690), *reinterpret_cast<long*>((void*)(unsigned)g_0097b120));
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
