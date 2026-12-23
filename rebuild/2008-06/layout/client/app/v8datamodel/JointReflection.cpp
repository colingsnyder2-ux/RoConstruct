// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/JointInstance.h"

namespace R = RBX::Reflection;

template std::auto_ptr<R::TypedPropertyDescriptor<RBX::PartInstance*>::GetSet> R::PropDescriptor<RBX::JointInstance,
    RBX::PartInstance*>::getset(RBX::PartInstance* (RBX::JointInstance::*)() const,
    void (RBX::JointInstance::*)(RBX::PartInstance*));
template std::auto_ptr<R::TypedPropertyDescriptor<G3D::CoordinateFrame>::GetSet> R::PropDescriptor<RBX::JointInstance,
    G3D::CoordinateFrame>::getset(const G3D::CoordinateFrame& (RBX::JointInstance::*)() const,
    void (RBX::JointInstance::*)(const G3D::CoordinateFrame&));
template std::auto_ptr<R::TypedPropertyDescriptor<float>::GetSet> R::PropDescriptor<RBX::Motor, float>::getset(
    float (RBX::Motor::*)() const, void (RBX::Motor::*)(float));

template R::RefPropDescriptor<RBX::JointInstance, RBX::PartInstance>::RefPropDescriptor(const char*, const char*,
    RBX::PartInstance* (RBX::JointInstance::*)() const, void (RBX::JointInstance::*)(RBX::PartInstance*),
    R::PropertyDescriptor::Functionality);
