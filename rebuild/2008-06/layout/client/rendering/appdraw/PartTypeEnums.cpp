// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppDraw/Part.h"
#include "reflection/enumconverter.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
		EnumDesc<Part::PartType>::EnumDesc() : EnumDescriptor("PartType", typeid(Part::PartType))
		{
			addPair(Part::BALL_PART, "Ball");
			addPair(Part::BLOCK_PART, "Block");
			addPair(Part::CYLINDER_PART, "Cylinder");
		}

	} // namespace Reflection
} // namespace RBX
