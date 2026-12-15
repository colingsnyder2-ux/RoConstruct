// 2008-06 BrickMap static-local provider, copied from native BrickColorMapSingleton.cpp.
#include "v8datamodel/BrickColor.h"

namespace RBX
{
	BrickColor::BrickMap& BrickColor::BrickMap::singleton()
	{
		static BrickMap map;
		return map;
	}
}
