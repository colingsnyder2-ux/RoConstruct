// =============================================================================
// UtilMiscK.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/UtilMiscK.cpp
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

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "reflection/type.h"
#include "util/ContentProvider.h"
#include <boost/any.hpp>
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "boost/shared_ptr.hpp"
#include "util/Name.h"
#include "reflection/Metadata.h"
#include "v8tree/Instance.h"
#include "util/Object.h"
#include "v8datamodel/DebugSettings.h"
#include "AuthoringSettings.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/ModelInstance.h"
#include "reflection/reflection.h"
#include "util/Sound.h"

namespace RBX { namespace Reflection {
		template<class T> T Value::get() const
		{
			if (isType<T>()) return boost::any_cast<const T&>(value);
			Value copy(*this);
			return copy.convert<T>();
		}
		template ContentId Value::get<ContentId>() const;
}}

namespace RBX
{

	template<> template<>
	inline boost::shared_ptr<DHTMLWindowService> Creatable<Instance>::create<DHTMLWindowService>()
	{
		return boost::shared_ptr<DHTMLWindowService>(new DHTMLWindowService(), Deleter());
	}

	template boost::shared_ptr<Reflection::Metadata::Events> Creatable<Instance>::create<Reflection::Metadata::Events>();

	// INFERRED: sub_0040d690 (placeholder name for 0040d690 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)

	boost::shared_ptr<Object> __stdcall sub_0040d690()
	{
		return Creatable<Instance>::create<DHTMLWindowService>();
	}

}

// INFERRED: sub_0040d740 (placeholder name for 0040d740 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#define NATIVE_DEBUGSETTINGS_PENDING

namespace RBX
{

	boost::shared_ptr<Object> __stdcall sub_0040d740()
	{
		return Creatable<Instance>::create<DebugSettings>();
	}

	// INFERRED: sub_0040d8a0 (placeholder name for 0040d8a0 from the identity tier; body byte-proved against the native headers by the placeholder lane)

	boost::shared_ptr<Object> __stdcall sub_0040d8a0()
	{
		return Creatable<Instance>::create<AuthoringSettings>();
	}

	// INFERRED: sub_0040de90 (placeholder name for 0040de90 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)

	boost::shared_ptr<Object> __stdcall sub_0040de90()
	{
		return Creatable<Instance>::create<Hole>();
	}

	// INFERRED: sub_004149e0 (placeholder name for 004149e0 from the identity tier; body byte-proved against the native headers by the placeholder lane)

	boost::shared_ptr<Object> __stdcall sub_004149e0()
	{
		return Creatable<Instance>::create<ModelInstance>();
	}

}

template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)() const,
	void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)() const,
	void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType const&),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)(),
	void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType),
	RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(
	char const*,
	char const*,
	RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)(),
	void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType const&),
	RBX::Reflection::PropertyDescriptor::Functionality);

template class RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,
	enum RBX::Soundscape::ReverbType>;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class RBX::Reflection::BoundFuncDesc<class RBX::Soundscape::SoundChannel,void(void),0>;
