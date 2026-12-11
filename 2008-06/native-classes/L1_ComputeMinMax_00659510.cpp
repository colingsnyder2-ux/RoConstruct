// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// L1 queue batch (inactive): 00659510 ExSpatialHash::computeMinMax(level, extents, min, max): floor(low / cell) and
// floor(high / cell) with cell = gridSize << level (the 00659460 cell-index form twice). Free cdecl stand-in; owner adds the alias.
// INFERRED: the free-function form and argument order (level, extents, min&, max&) from the asm (shift in [esp+0x24], extents
// pointer [esp+0x28], two out pointers).
#include "util/Vector3int32.h"
#include "util/Extents.h"
#include "v8world/SpatialHash2008.h"

namespace RBX {

static inline Vector3int32 cellOf(int shift, const G3D::Vector3& value)
{
	double scale = 1.0 / (double)(SpatialHash::gridSize << shift);
	G3D::Vector3 scaled;
	scaled.x = (float)(value.x * scale);
	scaled.y = (float)(value.y * scale);
	scaled.z = (float)(value.z * scale);
	return Vector3int32::floor(scaled);
}

void __cdecl L1_computeMinMax_00659510(int level, const Extents& extents, Vector3int32& min, Vector3int32& max)
{
	min = cellOf(level, extents.min());
	max = cellOf(level, extents.max());
}

}
