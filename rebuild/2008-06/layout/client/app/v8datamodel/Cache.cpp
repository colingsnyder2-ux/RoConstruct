// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <map>
#include "v8datamodel/BrickColor.h"
#include "G3D/Color4.h"
#include "util/GuidRegistry.h"

namespace PlayerNativeMaterial
{
	namespace
	{
		struct Cache
		{
			std::map<RBX::BrickColor::Number, G3D::Color4> colors;
			std::map<RBX::BrickColor::Number, G3D::Color4> specular;
			RBX::GuidRegistryMutex mutex;
			Cache();
		};

		Cache::Cache()
		{
		}

		Cache* cache;

	}
}
void __cdecl initialize(void)
{
	PlayerNativeMaterial::cache = new PlayerNativeMaterial::Cache;
}
