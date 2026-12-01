// 00599f80 ?fromPrimitive@PartInstance@RBX@@SAPAV12@PAVPrimitive@2@@Z: mechanical analog rewrite (analog_convert2.py), byte-proved standalone
#include "v8datamodel/PartInstance.h"

RBX::PartInstance * RBX::PartInstance::fromPrimitive(RBX::Primitive * p)
{
    if (p != 0) {
        char* q = *(char**)((char*)p + 0xa4);
        if (q != 0)
            return (PartInstance*)(q - 0x1c0);
    }
    return 0;
}

#include "v8datamodel/DataModel.h"

namespace RBX { class RunService; }

// INFERRED: the target is a single tail jmp to 0x0044f3c0, a void(void) cdecl function.
extern "C" void fn_0044f3c0();

// INFERRED: DataModel.h pulls in ServiceProvider.h (v8datamodel/ServiceProvider.h does not exist
// as a standalone path), which declares this static member template.
template<>
void RBX::ServiceProvider::callDoGetClassIndex<RBX::RunService>()
{
    fn_0044f3c0();
}

#include "v8datamodel/Selection.h"

// INFERRED: Vendor template body; disassembly labels for callees differ.
// INFERRED: Byte match and callee identity remain unverified.
template<>
template<>
boost::shared_ptr<RBX::Selection>
RBX::Creatable<RBX::Instance>::create<RBX::Selection>()
{
    return boost::shared_ptr<RBX::Selection>(new RBX::Selection(), Deleter());
}

// 004914f0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/ModelInstance.h"

namespace boost {

template<class Target, class Source>
Target polymorphic_cast(Source* x)
{
	Target tmp = dynamic_cast<Target>(x);
	if (tmp == 0)
		throw std::bad_cast("bad cast");
	return tmp;
}

template RBX::ModelInstance* polymorphic_cast<RBX::ModelInstance*, RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase*);

}

// INFERRED: the vendor g3d-6.09 code was built with /fp:fast; the pragma below approximates it.
#pragma float_control(precise, off, push)

namespace {

struct Vector3 {
    float x, y, z;
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    // INFERRED: float-wise copy (the original copies via the FPU, not integer moves).
    Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}
    Vector3& operator=(const Vector3& v) { x = v.x; y = v.y; z = v.z; return *this; }

    // INFERRED: Vector3::zero() is inlined with its own static guard bit.
    static const Vector3& zero() {
        static const Vector3 v(0.0f, 0.0f, 0.0f);
        return v;
    }
};

struct AABB {
    Vector3 lo;
    Vector3 hi;
    AABB(const Vector3& l, const Vector3& h) : lo(l), hi(h) {}
};

}

// INFERRED: a static AABB built from two Vector3::zero() corners (24 bytes at 0x975550).
extern "C" const AABB* fn_00583860()
{
    static const AABB b(Vector3::zero(), Vector3::zero());
    return &b;
}

#pragma float_control(pop)

// 00609590: explicit instantiation of the class the body at 00609590 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/PVInstance.h"

template class RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>;
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(char const*, char const*, RBX::Controller::ControllerType (RBX::PVInstance::*)() const, void (RBX::PVInstance::*)(RBX::Controller::ControllerType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(char const*, char const*, RBX::Controller::ControllerType (RBX::PVInstance::*)() const, void (RBX::PVInstance::*)(RBX::Controller::ControllerType const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(char const*, char const*, RBX::Controller::ControllerType (RBX::PVInstance::*)(), void (RBX::PVInstance::*)(RBX::Controller::ControllerType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PVInstance,enum RBX::Controller::ControllerType>::EnumPropDescriptor(char const*, char const*, RBX::Controller::ControllerType (RBX::PVInstance::*)(), void (RBX::PVInstance::*)(RBX::Controller::ControllerType const&), RBX::Reflection::PropertyDescriptor::Functionality);

// 004ac320: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "v8datamodel/JointInstance.h"

// INFERRED: sSnap is declared in v8datamodel/JointInstance.h and defined nowhere in the native tree; its value is read from the image.
namespace RBX { const char sSnap[] = "Snap"; }
template void RBX::Name::callDoDeclare<RBX::sSnap>();
