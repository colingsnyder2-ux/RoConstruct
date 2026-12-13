// 005863e0: RBX::Reflection::Value::get<RBX::ContentId>() const (registry placeholder func_005863e0).
// Identity: thiscall ret 4 with a hidden ContentId result (std::string copy + the +0x1c word); type_info compare
// against 0092bf44 (??_R0?AVContentId@RBX@@@8), any_cast<ContentId> 00586140 on the held any (+4); otherwise a Value
// copy (any clone, slot 2) and convert<ContentId> 0056eff0 (AppUnit564_2008ValueConvert.cpp). Same template body as
// ValueGetTextureId_00597e40.cpp / ValueGetMeshId.cpp.
#include "reflection/type.h"
#include "util/ContentProvider.h"
#include <boost/any.hpp>

namespace RBX { namespace Reflection {
// 005863e0
template<class T> T Value::get() const
{
	if (isType<T>()) return boost::any_cast<const T&>(value);
	Value copy(*this);
	return copy.convert<T>();
}
template ContentId Value::get<ContentId>() const;
}}

// 0040d290: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "boost/shared_ptr.hpp"
#include "util/Name.h"

namespace RBX {

template<> template<>
inline boost::shared_ptr<DHTMLWindowService> Creatable<Instance>::create<DHTMLWindowService>() // dnr: inline (select-any) so the header-side implicit copies and this one fold (LNK4006 dup cut)
{
	return boost::shared_ptr<DHTMLWindowService>(new DHTMLWindowService(), Deleter());
}

}

// 0040d390: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "reflection/Metadata.h"

namespace RBX {

template boost::shared_ptr<Reflection::Metadata::Events> Creatable<Instance>::create<Reflection::Metadata::Events>();

}

// INFERRED: sub_0040d690 (placeholder name for 0040d690 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8tree/Instance.h"
#include "util/Object.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0040d690()
{
	return Creatable<Instance>::create<DHTMLWindowService>();
}

}

// INFERRED: sub_0040d740 (placeholder name for 0040d740 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#define NATIVE_DEBUGSETTINGS_PENDING
#include "v8datamodel/DebugSettings.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0040d740()
{
	return Creatable<Instance>::create<DebugSettings>();
}

}

// INFERRED: sub_0040d8a0 (placeholder name for 0040d8a0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "AuthoringSettings.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0040d8a0()
{
	return Creatable<Instance>::create<AuthoringSettings>();
}

}

// INFERRED: sub_0040de90 (placeholder name for 0040de90 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/Feature.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0040de90()
{
	return Creatable<Instance>::create<Hole>();
}

}

// INFERRED: sub_004149e0 (placeholder name for 004149e0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/ModelInstance.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004149e0()
{
	return Creatable<Instance>::create<ModelInstance>();
}

}

// 005bc090: explicit instantiation of the class the body at 005bc090 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/reflection.h"
#include "util/Sound.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Soundscape::SoundChannel,void __cdecl(void),0>;

// 005bcb60: explicit instantiation of the class the body at 005bcb60 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>;
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(char const*, char const*, RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)() const, void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(char const*, char const*, RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)() const, void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(char const*, char const*, RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)(), void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(char const*, char const*, RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)(), void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType const&), RBX::Reflection::PropertyDescriptor::Functionality);
