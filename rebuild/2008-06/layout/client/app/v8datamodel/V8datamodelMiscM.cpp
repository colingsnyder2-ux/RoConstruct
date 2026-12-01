// 005802b0 ?create@Creator@?$FactoryProduct@VHole@RBX@@VFeature@2@$1?sHole@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Feature.h"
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Hole, RBX::Feature, RBX::sHole>::Creator::create() const;

// 005ef690: explicit instantiation of the class the body at 005ef690 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/FaceInstance.h"

template class RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance,enum RBX::NormalId>;
template RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance,enum RBX::NormalId>::EnumPropDescriptor(char const*, char const*, RBX::NormalId (RBX::FaceInstance::*)() const, void (RBX::FaceInstance::*)(RBX::NormalId), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance,enum RBX::NormalId>::EnumPropDescriptor(char const*, char const*, RBX::NormalId (RBX::FaceInstance::*)() const, void (RBX::FaceInstance::*)(RBX::NormalId const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance,enum RBX::NormalId>::EnumPropDescriptor(char const*, char const*, RBX::NormalId (RBX::FaceInstance::*)(), void (RBX::FaceInstance::*)(RBX::NormalId), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::FaceInstance,enum RBX::NormalId>::EnumPropDescriptor(char const*, char const*, RBX::NormalId (RBX::FaceInstance::*)(), void (RBX::FaceInstance::*)(RBX::NormalId const&), RBX::Reflection::PropertyDescriptor::Functionality);

// 0060bd80: explicit instantiation of the class the body at 0060bd80 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::NormalId>;
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::NormalId>::EnumPropDescriptor(char const*, char const*, RBX::NormalId (RBX::Feature::*)() const, void (RBX::Feature::*)(RBX::NormalId), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::NormalId>::EnumPropDescriptor(char const*, char const*, RBX::NormalId (RBX::Feature::*)() const, void (RBX::Feature::*)(RBX::NormalId const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::NormalId>::EnumPropDescriptor(char const*, char const*, RBX::NormalId (RBX::Feature::*)(), void (RBX::Feature::*)(RBX::NormalId), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::NormalId>::EnumPropDescriptor(char const*, char const*, RBX::NormalId (RBX::Feature::*)(), void (RBX::Feature::*)(RBX::NormalId const&), RBX::Reflection::PropertyDescriptor::Functionality);

// 0060c040: explicit instantiation of the class the body at 0060c040 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::TopBottom>;
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::TopBottom>::EnumPropDescriptor(char const*, char const*, RBX::Feature::TopBottom (RBX::Feature::*)() const, void (RBX::Feature::*)(RBX::Feature::TopBottom), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::TopBottom>::EnumPropDescriptor(char const*, char const*, RBX::Feature::TopBottom (RBX::Feature::*)() const, void (RBX::Feature::*)(RBX::Feature::TopBottom const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::TopBottom>::EnumPropDescriptor(char const*, char const*, RBX::Feature::TopBottom (RBX::Feature::*)(), void (RBX::Feature::*)(RBX::Feature::TopBottom), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::TopBottom>::EnumPropDescriptor(char const*, char const*, RBX::Feature::TopBottom (RBX::Feature::*)(), void (RBX::Feature::*)(RBX::Feature::TopBottom const&), RBX::Reflection::PropertyDescriptor::Functionality);

// 0060c180: explicit instantiation of the class the body at 0060c180 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::LeftRight>;
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::LeftRight>::EnumPropDescriptor(char const*, char const*, RBX::Feature::LeftRight (RBX::Feature::*)() const, void (RBX::Feature::*)(RBX::Feature::LeftRight), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::LeftRight>::EnumPropDescriptor(char const*, char const*, RBX::Feature::LeftRight (RBX::Feature::*)() const, void (RBX::Feature::*)(RBX::Feature::LeftRight const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::LeftRight>::EnumPropDescriptor(char const*, char const*, RBX::Feature::LeftRight (RBX::Feature::*)(), void (RBX::Feature::*)(RBX::Feature::LeftRight), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::LeftRight>::EnumPropDescriptor(char const*, char const*, RBX::Feature::LeftRight (RBX::Feature::*)(), void (RBX::Feature::*)(RBX::Feature::LeftRight const&), RBX::Reflection::PropertyDescriptor::Functionality);

// 0060c260: explicit instantiation of the class the body at 0060c260 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::InOut>;
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::InOut>::EnumPropDescriptor(char const*, char const*, RBX::Feature::InOut (RBX::Feature::*)() const, void (RBX::Feature::*)(RBX::Feature::InOut), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::InOut>::EnumPropDescriptor(char const*, char const*, RBX::Feature::InOut (RBX::Feature::*)() const, void (RBX::Feature::*)(RBX::Feature::InOut const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::InOut>::EnumPropDescriptor(char const*, char const*, RBX::Feature::InOut (RBX::Feature::*)(), void (RBX::Feature::*)(RBX::Feature::InOut), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::InOut>::EnumPropDescriptor(char const*, char const*, RBX::Feature::InOut (RBX::Feature::*)(), void (RBX::Feature::*)(RBX::Feature::InOut const&), RBX::Reflection::PropertyDescriptor::Functionality);

// 0060b7d0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/GlobalSettings.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sGlobalSettings>();

// 0060b840: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/JointInstance.h"

template void RBX::Name::callDoDeclare<RBX::sGlue>();
