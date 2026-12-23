// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <string>
#include "G3D/CoordinateFrame.h"
#include "util/Utilities.h"

namespace RBX
{
	template<>
	std::string StringConverter<G3D::CoordinateFrame>::convertToString(const G3D::CoordinateFrame& value)
	{
		std::string result = StringConverter<G3D::Vector3>::convertToString(value.translation);
		for (int r = 0; r < 3; ++r)
		{
			for (int c = 0; c < 3; ++c)
			{
				result += ", ";
				result += StringConverter<float>::convertToString(value.rotation[r][c]);
			}
		}
		return result;
	}
}
