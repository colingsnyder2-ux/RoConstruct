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

// 00578480 ?create@Creator@?$FactoryProduct@VTool@RBX@@VBackpackItem@2@$1?sTool@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boost: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Hopper.h"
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Tool, RBX::BackpackItem, RBX::sTool>::Creator::create() const;

// 00616b00: explicit instantiation of the class the body at 00616b00 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "v8datamodel/Selection.h"
#include "v8tree/Instance.h"

template class RBX::FilteredSelection<class RBX::Instance>;

// 00616da0: explicit instantiation of the class the body at 00616da0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::FilteredSelection<class RBX::Instance>;

// INFERRED: RBX::Stats::Item::sub_005ca3e0 (placeholder name for 005ca3e0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "Replicator.h"

namespace RBX {

float __fastcall sub_005ca3e0(const void* self)
{
    const unsigned char* p = (const unsigned char*)self;
    if (p[2] != 0)
        return 1.0f;
    if (p[3] != 0)
        return -1.0f;
    return 0.0f;
}

}

// INFERRED: RBX::Stats::Item::sub_005ca400 (placeholder name for 005ca400 from the identity tier; body byte-proved against the native headers by the placeholder lane)

float __fastcall sub_005ca400(void* self)
{
    const unsigned char* p = (const unsigned char*)self;
    if (p[4] != 0)
        return 1.0f;
    if (p[5] != 0)
        return -1.0f;
    return 0.0f;
}
