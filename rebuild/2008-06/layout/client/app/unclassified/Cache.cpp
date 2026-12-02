// =============================================================================
// Cache.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Cache.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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

