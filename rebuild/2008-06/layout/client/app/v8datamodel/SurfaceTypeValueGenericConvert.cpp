// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/type.h"
#include "util/SurfaceType.h"
#include "util/Utilities.h"
#include "G3D/format.h"
#include "util/SurfaceTypeType.h"
#include <stdexcept>

namespace RBX
{
	namespace Reflection
	{
		template<>
		SurfaceType& Value::genericConvert<SurfaceType>()
		{
			SurfaceType* id = boost::any_cast<SurfaceType>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				boost::any_cast<std::string>(&value);
			}
			throw std::runtime_error(G3D::format("Unable to cast %s to %s", _type->tag.name.c_str(), Type::singleton<SurfaceType>().tag.name.c_str()));
		}
	}
}
