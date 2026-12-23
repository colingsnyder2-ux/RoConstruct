// =============================================================================
// EnumPropDescriptorFeatureMethods.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/EnumPropDescriptorFeatureMethods.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/PartInstance.h"
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/Feature.h"
#include "AuthoringSettings.h"
#include "util/Object.h"
#include "v8datamodel/GlobalSettings.h"
#include "util/Name.h"
#include "v8datamodel/JointInstance.h"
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

	((RBX::PartInstance*)self)->RBX::PartInstance::~PartInstance();
}

template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::NormalId>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::NormalId (RBX::Feature::*)() const,
	void (RBX::Feature::*)(RBX::NormalId),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::NormalId>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::NormalId (RBX::Feature::*)() const,
	void (RBX::Feature::*)(RBX::NormalId const&),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::NormalId>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::NormalId (RBX::Feature::*)(),
	void (RBX::Feature::*)(RBX::NormalId),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::NormalId>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::NormalId (RBX::Feature::*)(),
	void (RBX::Feature::*)(RBX::NormalId const&),
	RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::TopBottom>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Feature::TopBottom (RBX::Feature::*)() const,
	void (RBX::Feature::*)(RBX::Feature::TopBottom),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::TopBottom>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Feature::TopBottom (RBX::Feature::*)() const,
	void (RBX::Feature::*)(RBX::Feature::TopBottom const&),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::TopBottom>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Feature::TopBottom (RBX::Feature::*)(),
	void (RBX::Feature::*)(RBX::Feature::TopBottom),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::TopBottom>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Feature::TopBottom (RBX::Feature::*)(),
	void (RBX::Feature::*)(RBX::Feature::TopBottom const&),
	RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::LeftRight>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Feature::LeftRight (RBX::Feature::*)() const,
	void (RBX::Feature::*)(RBX::Feature::LeftRight),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::LeftRight>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Feature::LeftRight (RBX::Feature::*)() const,
	void (RBX::Feature::*)(RBX::Feature::LeftRight const&),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::LeftRight>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Feature::LeftRight (RBX::Feature::*)(),
	void (RBX::Feature::*)(RBX::Feature::LeftRight),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::LeftRight>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Feature::LeftRight (RBX::Feature::*)(),
	void (RBX::Feature::*)(RBX::Feature::LeftRight const&),
	RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::InOut>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Feature::InOut (RBX::Feature::*)() const,
	void (RBX::Feature::*)(RBX::Feature::InOut),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::InOut>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Feature::InOut (RBX::Feature::*)() const,
	void (RBX::Feature::*)(RBX::Feature::InOut const&),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::InOut>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Feature::InOut (RBX::Feature::*)(),
	void (RBX::Feature::*)(RBX::Feature::InOut),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::InOut>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Feature::InOut (RBX::Feature::*)(),
	void (RBX::Feature::*)(RBX::Feature::InOut const&),
	RBX::Reflection::PropertyDescriptor::Functionality);

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::FactoryProduct() {}

	template<typename Class, typename DerivedClass, const char* ClassName>
	DescribedCreatable<Class, DerivedClass, ClassName>::DescribedCreatable() {}

	template<typename Class, typename DerivedClass, const char* ClassName>
	inline const Name& FactoryProduct<Class, DerivedClass, ClassName>::getClassName() const
	{
		return Name::declare<ClassName>();
	}

	// util/Object.h declares Creator::create() only; this is the definition every Creator vtable slot 0 reaches.
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

namespace M = RBX::Reflection::Metadata;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Classes, RBX::Instance,
    M::sClasses>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Properties, M::Members,
    M::sProperties>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Functions, M::Members,
    M::sFunctions>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Events, M::Members,
    M::sEvents>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<AuthoringSettings, RBX::GlobalSettings::Item,
    sAuthoringSettings>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Class, M::Item,
    M::sClass>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Member, M::Item,
    M::sMember>::Creator::create() const;

template class RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::NormalId>;
template class RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::TopBottom>;
template class RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::LeftRight>;
template class RBX::Reflection::EnumPropDescriptor<class RBX::Feature,enum RBX::Feature::InOut>;
template RBX::FactoryProduct<M::Events, M::Members, M::sEvents>::FactoryProduct();
template RBX::FactoryProduct<M::Class, M::Item, M::sClass>::FactoryProduct();
template RBX::FactoryProduct<M::Member, M::Item, M::sMember>::FactoryProduct();
template RBX::DescribedCreatable<M::Classes, RBX::Instance, M::sClasses>::DescribedCreatable();
template RBX::DescribedCreatable<M::Properties, M::Members, M::sProperties>::DescribedCreatable();
template RBX::DescribedCreatable<M::Functions, M::Members, M::sFunctions>::DescribedCreatable();
template RBX::DescribedCreatable<M::Events, M::Members, M::sEvents>::DescribedCreatable();
template RBX::DescribedCreatable<M::Class, M::Item, M::sClass>::DescribedCreatable();
template RBX::DescribedCreatable<M::Member, M::Item, M::sMember>::DescribedCreatable();
template const RBX::Name& RBX::FactoryProduct<M::Functions, M::Members, M::sFunctions>::getClassName() const;
template const RBX::Name& RBX::FactoryProduct<M::Events, M::Members, M::sEvents>::getClassName() const;
template const RBX::Name& RBX::FactoryProduct<M::Member, M::Item, M::sMember>::getClassName() const;
template boost::shared_ptr<M::Classes> RBX::Creatable<RBX::Instance>::create<M::Classes>();
template boost::shared_ptr<M::Properties> RBX::Creatable<RBX::Instance>::create<M::Properties>();
template boost::shared_ptr<M::Functions> RBX::Creatable<RBX::Instance>::create<M::Functions>();
template boost::shared_ptr<M::Events> RBX::Creatable<RBX::Instance>::create<M::Events>();
template boost::shared_ptr<M::Member> RBX::Creatable<RBX::Instance>::create<M::Member>();
template class boost::shared_ptr<AuthoringSettings>;
template class boost::shared_ptr<RBX::Object>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Class>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Classes>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Events>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Functions>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Member>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Properties>;
template void RBX::Name::callDoDeclare<RBX::sGlobalSettings>();
template void RBX::Name::callDoDeclare<RBX::sGlue>();
