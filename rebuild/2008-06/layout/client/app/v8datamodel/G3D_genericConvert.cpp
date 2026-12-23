// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/type.h"
#include "util/Utilities.h"
#include "util/ContentProvider.h"
#include "G3D/format.h"
#include "G3D/Vector3.h"
#include "G3D/Color3.h"
#include "G3D/CoordinateFrame.h"
#include "G3D/Vector2int16.h"
#include "v8datamodel/BrickColor.h"
#include "v8tree/Instance.h"
#include <stdexcept>

namespace RBX
{
	namespace Reflection
	{
		template<class T>
		T& Value::genericConvert()
		{
			T* id = boost::any_cast<T>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				T v;
				if (StringConverter<T>::convertToValue(*boost::any_cast<std::string>(&value), v))
				{
					value = v;
					_type = &Type::singleton<T>();
					return *boost::any_cast<T>(&value);
				}
			}
			throw std::runtime_error(
			    G3D::format("Unable to cast %s to %s", _type->tag.c_str(), Type::singleton<T>().tag.c_str()));
		}

		template G3D::CoordinateFrame& Value::genericConvert<G3D::CoordinateFrame>();
	}
}
