// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/TextureId.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
		TextureId& Value::convert<TextureId>()
		{
			if (isType<std::string>())
			{
				value = TextureId(boost::any_cast<std::string>(value));
				_type = &Type::singleton<ContentId>();
			}
			return genericConvert<TextureId>();
		}
	}
}
