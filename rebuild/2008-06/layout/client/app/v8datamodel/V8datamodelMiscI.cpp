extern "C" char g_00845f30[];   // INFERRED: unnamed global at 0x00845f30 in the original
extern "C" char g_00845f4c[];   // INFERRED: unnamed global at 0x00845f4c in the original
extern "C" char g_00845f54[];   // INFERRED: unnamed global at 0x00845f54 in the original
extern "C" char g_00845f60[];   // INFERRED: unnamed global at 0x00845f60 in the original
extern "C" char g_00845f78[];   // INFERRED: unnamed global at 0x00845f78 in the original
extern "C" char g_00845f84[];   // INFERRED: unnamed global at 0x00845f84 in the original
extern "C" char g_00845f94[];   // INFERRED: unnamed global at 0x00845f94 in the original
extern "C" char g_00845fa0[];   // INFERRED: unnamed global at 0x00845fa0 in the original
extern "C" char g_00845fb0[];   // INFERRED: unnamed global at 0x00845fb0 in the original
extern "C" char g_00845fc0[];   // INFERRED: unnamed global at 0x00845fc0 in the original
extern "C" char g_00845fd0[];   // INFERRED: unnamed global at 0x00845fd0 in the original
extern "C" char g_00845fe0[];   // INFERRED: unnamed global at 0x00845fe0 in the original
extern "C" char g_00845ff0[];   // INFERRED: unnamed global at 0x00845ff0 in the original
extern "C" char g_00846000[];   // INFERRED: unnamed global at 0x00846000 in the original
extern "C" char g_00846008[];   // INFERRED: unnamed global at 0x00846008 in the original
extern "C" char g_00846010[];   // INFERRED: unnamed global at 0x00846010 in the original
extern "C" char g_0084601c[];   // INFERRED: unnamed global at 0x0084601c in the original
extern "C" void __fastcall fn_0059b970(void* self);

extern "C" void __fastcall fn_0062b970(void* self, int unusedEdx)
{
    int* words = (int*)self;
    int* table = *(int**)&words[77];

    words[0]   = ((int)&g_0084601c);
    words[4]   = ((int)&g_00846010);
    words[5]   = ((int)&g_00846008);
    words[8]   = ((int)&g_00846000);
    words[9]   = ((int)&g_00845ff0);
    words[17]  = ((int)&g_00845fe0);
    words[25]  = ((int)&g_00845fd0);
    words[33]  = ((int)&g_00845fc0);
    words[41]  = ((int)&g_00845fb0);
    words[49]  = ((int)&g_00845fa0);
    words[76]  = ((int)&g_00845f94);
    words[104] = ((int)&g_00845f84);
    words[112] = ((int)&g_00845f78);
    words[115] = ((int)&g_00845f60);

    *(int*)((char*)self + 0x134 + table[1]) = ((int)&g_00845f54);
    table = *(int**)&words[77];
    *(int*)((char*)self + 0x134 + table[2]) = ((int)&g_00845f4c);
    table = *(int**)&words[77];
    *(int*)((char*)self + 0x134 + table[3]) = ((int)&g_00845f30);

    table = *(int**)&words[77];
    int offset = table[1];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2b8;

    table = *(int**)&words[77];
    offset = table[2];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2c0;

    table = *(int**)&words[77];
    offset = table[3];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2c8;

    fn_0059b970(self);
}

// 00580230 ??$create@VHole@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VHole@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Feature.h"
#include "util/Object.h"

template boost::shared_ptr<RBX::Hole> RBX::Creatable<RBX::Instance>::create<RBX::Hole>();

// 005802b0 ?create@Creator@?$FactoryProduct@VHole@RBX@@VFeature@2@$1?sHole@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)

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
