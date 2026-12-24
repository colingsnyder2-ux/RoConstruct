// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/ContentProvider.h"
#include "G3D/CoordinateFrame.h"
#include "reflection/type.inl"

namespace RBX
{
	namespace Reflection
	{
		template G3D::CoordinateFrame& Value::genericConvert<G3D::CoordinateFrame>();

		template G3D::Vector2int16& Value::genericConvert<G3D::Vector2int16>();
	}
}
