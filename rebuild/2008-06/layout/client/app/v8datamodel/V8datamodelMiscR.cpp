#include "v8datamodel/Selection.h"

// INFERRED: Creatable<Instance>::create<T>() is defined generically in the header as
// shared_ptr<T>(new T(), Deleter()). An explicit instantiation emits the 2008 code for T = Selection.
template boost::shared_ptr<RBX::Selection> RBX::Creatable<RBX::Instance>::create<RBX::Selection>();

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

// 0048ad70: ServiceProvider::callDoGetClassIndex<RBX::SpawnerService>, a 5-byte jump to 0048a4c0. The functions that pass this thunk to call_once then declare the class name "SpawnerService", the name of RBX::SpawnerService (thunk_lane.py, no model)
#include "../../../../native-classes/ServiceProvider.cpp"
#include "v8datamodel/SpawnerService.h"

template void RBX::ServiceProvider::callDoGetClassIndex<RBX::SpawnerService>();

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

// 00409140 ??$create@VTeam@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VTeam@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Team.h"
#include "util/Object.h"

template boost::shared_ptr<RBX::Team> RBX::Creatable<RBX::Instance>::create<RBX::Team>();
