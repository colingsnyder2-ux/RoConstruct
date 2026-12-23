// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/NormalId.h"
#include "reflection/enumconverter.h"

namespace RBX
{
namespace Reflection
{
template <>
EnumDesc<NormalId>::EnumDesc() : EnumDescriptor("NormalId", typeid(NormalId))
{
	addPair(NORM_Y, "Top");
	addPair(NORM_Y_NEG, "Bottom");
	addPair(NORM_Z, "Back");
	addPair(NORM_Z_NEG, "Front");
	addPair(NORM_X, "Right");
	addPair(NORM_X_NEG, "Left");
}

}
}
