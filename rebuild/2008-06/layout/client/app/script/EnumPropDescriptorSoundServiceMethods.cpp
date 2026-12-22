// 005863e0: RBX::Reflection::Value::get<RBX::ContentId>() const.
// Identity: thiscall ret 4 with a hidden ContentId result (std::string copy + the +0x1c word); type_info compare
// against 0092bf44 (??_R0?AVContentId@RBX@@@8), any_cast<ContentId> 00586140 on the held any (+4); otherwise a Value
// copy (any clone, slot 2) and convert<ContentId> 0056eff0 (AppUnit564_2008ValueConvert.cpp). Same template body as
// ValueGetTextureId_00597e40.cpp / ValueGetMeshId.cpp.
#include "reflection/type.h"
#include "util/ContentProvider.h"
#include <boost/any.hpp>
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "boost/shared_ptr.hpp"
#include "util/Name.h"
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "util/Sound.h"

namespace RBX { namespace Reflection {
// 005863e0
template<class T> T Value::get() const
{
	if (isType<T>()) return boost::any_cast<const T&>(value);
	Value copy(*this);
	return copy.convert<T>();
}
}}

// 0040d290: real name from the identity registry; body byte-proved against the native headers (named lane)

namespace RBX {

template<> template<>
inline boost::shared_ptr<DHTMLWindowService> Creatable<Instance>::create<DHTMLWindowService>() // dnr: inline (select-any) so the header-side implicit copies and this one fold (LNK4006 dup cut)
{
	return boost::shared_ptr<DHTMLWindowService>(new DHTMLWindowService(), Deleter());
}

}

// 0040d390: real name from the identity registry; body byte-proved against the native headers (named lane)

namespace RBX {

}

// 005bc090: explicit instantiation of the class the body at 005bc090 stores the vftable of (RTTI identity, twin_lane.py, no model)

// 005bcb60: explicit instantiation of the class the body at 005bcb60 stores the vftable of (RTTI identity, twin_lane.py, no model)

namespace RBX {
namespace Reflection {
template ContentId Value::get<ContentId>() const;
}
}
namespace RBX {
template boost::shared_ptr<Reflection::Metadata::Events> Creatable<Instance>::create<Reflection::Metadata::Events>();
}
template class RBX::Reflection::BoundFuncDesc<class RBX::Soundscape::SoundChannel,void __cdecl(void),0>;
template class RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>;
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(char const*, char const*, RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)() const, void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(char const*, char const*, RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)() const, void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(char const*, char const*, RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)(), void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::Soundscape::SoundService,enum RBX::Soundscape::ReverbType>::EnumPropDescriptor(char const*, char const*, RBX::Soundscape::ReverbType (RBX::Soundscape::SoundService::*)(), void (RBX::Soundscape::SoundService::*)(RBX::Soundscape::ReverbType const&), RBX::Reflection::PropertyDescriptor::Functionality);
