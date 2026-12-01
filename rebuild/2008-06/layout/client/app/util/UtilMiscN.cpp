// 0040d7f0 ?create@Creator@?$FactoryProduct@VEvents@Metadata@Reflection@RBX@@VMembers@234@$1?sEvents@234@3PADA@RBX@@UBE?AV?$shared_: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "reflection/Metadata.h"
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Reflection::Metadata::Events, RBX::Reflection::Metadata::Members, RBX::Reflection::Metadata::sEvents>::Creator::create() const;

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

// 0040d390: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/Name.h"

namespace RBX {

template boost::shared_ptr<Reflection::Metadata::Events> Creatable<Instance>::create<Reflection::Metadata::Events>();

}

// INFERRED: sub_0040d690 (placeholder name for 0040d690 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "v8tree/Instance.h"
#include "boost/shared_ptr.hpp"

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

// 005a8c10 ?on_eq@?$Bridge@PBVAllEnumDescriptors@Lua@RBX@@$0A@@Lua@RBX@@KAHPAUlua_State@@@Z: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include "LuaBridge2008/LuaArguments2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"

template class RBX::Lua::Bridge<RBX::Lua::AllEnumDescriptors const *,0>;
