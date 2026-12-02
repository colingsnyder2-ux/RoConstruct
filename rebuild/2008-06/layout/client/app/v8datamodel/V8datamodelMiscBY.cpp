// =============================================================================
// feature__AppUnit40C_2008Metadata.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/feature__AppUnit40C_2008Metadata.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "reflection/Metadata.h"
#include "AuthoringSettings.h"
#include "util/Object.h"

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::FactoryProduct() {}

	template<typename Class, typename DerivedClass, const char* ClassName>
	DescribedCreatable<Class, DerivedClass, ClassName>::DescribedCreatable() {}

	template<typename Class, typename DerivedClass, const char* ClassName>
	const Name& FactoryProduct<Class, DerivedClass, ClassName>::getClassName() const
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

template RBX::FactoryProduct<M::Events, M::Members, M::sEvents>::FactoryProduct();
template RBX::FactoryProduct<M::Class, M::Item, M::sClass>::FactoryProduct();
template RBX::FactoryProduct<M::Member, M::Item, M::sMember>::FactoryProduct();

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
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

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Classes, RBX::Instance, M::sClasses>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Properties, M::Members, M::sProperties>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Functions, M::Members, M::sFunctions>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Events, M::Members, M::sEvents>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<AuthoringSettings, RBX::GlobalSettings::Item, sAuthoringSettings>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Class, M::Item, M::sClass>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<M::Member, M::Item, M::sMember>::Creator::create() const;

template class boost::shared_ptr<AuthoringSettings>;
template class boost::shared_ptr<RBX::Object>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Class>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Classes>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Events>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Functions>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Member>;
template class boost::shared_ptr<RBX::Reflection::Metadata::Properties>;
