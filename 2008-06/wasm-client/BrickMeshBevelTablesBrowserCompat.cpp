// Browser-only name bridge for BrickMesh::buildBevel 004e3720 (native-classes/Fn_004e3720.cpp: atlas-index,
// rectangle and flag tables + margin). The brickcache-profile header used by ViewNewBrickMeshCtor.cpp and
// ViewNewBrickCacheRecovery2008.cpp (limb factory 004e54e0, which calls 004e3720 at 004e5590) types the three
// table pointers as int, so their calls name a different symbol. On wasm32 int and pointers are both 32-bit, so the
// call frames are identical; the int-typed name forwards to the 2008 body. Same pattern as the 3-argument bridge
// in browser_source_compat.py.
#include "ViewNew/BrickMesh.h"
#include "ViewNew/QuadVolume.h"
#include "v8datamodel/BrickColor.h"

extern "C" void _ZN3RBX7ViewNew9BrickMesh10buildBevelERKN3G3D7Vector3ENS0_18RenderSurfaceTypesENS_10BrickColorEiiif(
	RBX::ViewNew::BrickMesh* self, const G3D::Vector3& size, RBX::ViewNew::RenderSurfaceTypes surfaceTypes,
	RBX::BrickColor color, int atlasIndices, int rectangles, int flags, float margin)
{
	self->buildBevel(size, surfaceTypes, color, reinterpret_cast<const unsigned*>(atlasIndices),
		reinterpret_cast<const G3D::Vector4*>(rectangles), reinterpret_cast<const unsigned*>(flags), margin);
}
