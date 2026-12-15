// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include /fp:fast
// INFERRED: free helper next to Inferred_00659460.cpp (cell index of a point at a hash level): 006594b0 (94 B, cdecl,
// hidden result pointer, shift, point) writes six floats. Name and AABox result type inferred from the +0..0x14 store layout.
// NEAR MISS (92 of 94 B): target prefix through the (value + 1) sums matches; the target multiplies the three sums by one
// shared `fld st(0)`-duplicated cell (fld st0, fld st0, fmulp st5, fld st0, fmulp st3, fmulp st3) where this form emits
// two fewer dups. Rejected: AABox result (zero-inits the output), named cell float, per-component multiplies.
#include "v8world/SpatialHash2008.h"
#include <G3D/Vector3.h>

namespace RBX {

struct CellBounds { G3D::Vector3 lo, hi; CellBounds(const G3D::Vector3& l, const G3D::Vector3& h) : lo(l), hi(h) {} };   // INFERRED: six floats at +0..0x14

CellBounds sub_006594b0(int shift, const G3D::Vector3& value)
{
	G3D::Vector3 hiScaled = (value + G3D::Vector3(1.0f, 1.0f, 1.0f)) * (float)(SpatialHash::gridSize << shift);
	G3D::Vector3 loScaled = value * (float)(SpatialHash::gridSize << shift);
	return CellBounds(loScaled, hiScaled);
}

}
