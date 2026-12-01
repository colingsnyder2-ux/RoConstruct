// 00597740: Value::genericConvert<TextureId> (inactive, draft)
#include "reflection/type.h"
#include "util/Sound.h"
#include "util/TextureId.h"
#include "util/Utilities.h"
#include "G3D/format.h"
#include "AppUnit594_2008/TextureIdType2008.h"
#include <stdexcept>

namespace RBX
{
	namespace Reflection
	{
		template<>
		TextureId& Value::genericConvert<TextureId>()
		{
			TextureId* id = boost::any_cast<TextureId>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				Soundscape::SoundId v;
				if (StringConverter<Soundscape::SoundId>::convertToValue(*boost::any_cast<std::string>(&value), v))
				{
					value = v;
					_type = &Type::singleton<ContentId>();
					return *boost::any_cast<TextureId>(&value);
				}
			}
			throw std::runtime_error(G3D::format("Unable to cast %s to %s", _type->tag.name.c_str(), Type::singleton<ContentId>().tag.name.c_str()));
		}
	}
}

// 006154e0: Value::genericConvert<MeshId> (inactive, draft)
#include "util/MeshId.h"
#include "util/MeshIdType.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
		MeshId& Value::genericConvert<MeshId>()
		{
			MeshId* id = boost::any_cast<MeshId>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				MeshId v;
				if (StringConverter<MeshId>::convertToValue(*boost::any_cast<std::string>(&value), v))
				{
					value = v;
					_type = &Type::singleton<MeshId>();
					return *boost::any_cast<MeshId>(&value);
				}
			}
			throw std::runtime_error(G3D::format("Unable to cast %s to %s", _type->tag.name.c_str(), Type::singleton<MeshId>().tag.name.c_str()));
		}
	}
}

// INFERRED: sub_005c2920 (placeholder name for 005c2920 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"
#include "v8datamodel/Rocket.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c2920()
{
	return Creatable<Instance>::create<Rocket>();
}

}

// INFERRED: sub_00637aa0 (placeholder name for 00637aa0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "AppUnit49C_2008/Streaming2008.h"
#include "G3D/Color3.h"
#include "reflection/signal.h"

namespace RBX {
void sub_00637aa0(void* function_obj_ptr, G3D::Color3 a0)
{
	typedef Reflection::SignalDescImpl<1, void(G3D::Color3)>::GenericSlotAdapter FunctionObj;
	FunctionObj* f = reinterpret_cast<FunctionObj*>(function_obj_ptr);
	(*f)(a0);
}
}

// INFERRED: sub_00639f20 (placeholder name for 00639f20 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/Clothing.h"
#include "v8tree/Instance.h"
#include "util/Object.h"
#include "boost/shared_ptr.hpp"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00639f20()
{
	return Creatable<Instance>::create<Skin>();
}

}

// INFERRED: sub_00639fd0 (placeholder name for 00639fd0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00639fd0()
{
	return Creatable<Instance>::create<Skin>();
}

}

// INFERRED: sub_0063a080 (placeholder name for 0063a080 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Teams.h"

namespace RBX {

boost::shared_ptr<RBX::Object> __stdcall sub_0063a080()
{
	return RBX::Creatable<RBX::Instance>::create<RBX::Teams>();
}

}

// INFERRED: sub_0063a130 (placeholder name for 0063a130 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/DebrisService.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0063a130()
{
	return Creatable<Instance>::create<DebrisService>();
}

}

// INFERRED: sub_0063a1e0 (placeholder name for 0063a1e0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Team.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0063a1e0()
{
	return Creatable<Instance>::create<Team>();
}

}

// INFERRED: sub_0063a290 (placeholder name for 0063a290 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "script/Script.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0063a290()
{
	return Creatable<Instance>::create<Script>();
}

}
