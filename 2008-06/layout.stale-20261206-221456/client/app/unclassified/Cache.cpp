// native-flags: /O2 /EHsc /GS- /MD /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include /I{headers}/../../../tools/rbxgs/Client/Rendering/g3d/include /I{headers}/../../../tools/rbxgs/Client/boost_1_34_1/src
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

// 004f1990: the two map ctors (_Tree ctor 004f0fc0, ICF-shared) at +0 / +0x20, then GuidRegistryMutex 00563070 at +0x40.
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

