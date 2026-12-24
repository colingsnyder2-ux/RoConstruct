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
#include "reflection/type.inl"

namespace RBX
{
	namespace Reflection
	{
		template G3D::CoordinateFrame& Value::genericConvert<G3D::CoordinateFrame>();
	}
}

namespace RBX
{
	namespace Reflection
	{
		template G3D::Vector2int16& Value::genericConvert<G3D::Vector2int16>();
	}
}
