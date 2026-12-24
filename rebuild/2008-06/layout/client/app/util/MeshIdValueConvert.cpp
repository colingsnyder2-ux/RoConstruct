// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/MeshId.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
		MeshId& Value::convert<MeshId>()
		{
			if (isType<std::string>())
			{
				value = MeshId(boost::any_cast<std::string>(value));
				_type = &Type::singleton<
				    ContentId>(); // 00615761: call 0056cd80 (registry singleton<ContentId>), not singleton<MeshId> 00615490
			}
			return genericConvert<MeshId>();
		}
	}
}
