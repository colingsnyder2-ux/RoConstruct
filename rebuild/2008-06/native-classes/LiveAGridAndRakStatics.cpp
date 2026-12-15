// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// Live-undef providers:
//  * UNASSIGNED_SYSTEM_ADDRESS (RakNetTypes.h: {0xFFFFFFFF, 0xFFFF}); the 2008 build references it as an exported const.
//    Local struct with the RakNet SystemAddress layout (binaryAddress, port) so this unit stays independent of the RakNet headers,
//    whose own `const SystemAddress UNASSIGNED_SYSTEM_ADDRESS` has internal linkage.
//  * RBX::exToGrid(float, int): scalar form of the 00659460 / 00659510 cell index (floor(value / (gridSize << level))).
#include "util/Vector3int32.h"
#include "v8world/SpatialHash2008.h"
#include <math.h>

// INFERRED: layout of RakNet SystemAddress (tools/rbxgs raknet30 RakNetTypes.h): uint32 binaryAddress, uint16 port.
struct SystemAddress { unsigned int binaryAddress; unsigned short port; };
extern const SystemAddress UNASSIGNED_SYSTEM_ADDRESS;
const SystemAddress UNASSIGNED_SYSTEM_ADDRESS = { 0xFFFFFFFF, 0xFFFF };

namespace RBX
{
	// INFERRED: scalar analog of sub_00659460's per-axis math; the caller (ExSpatialHash::computeMinMax) has no recovered source.
	int exToGrid(float value, int level)
	{
		double scale = 1.0 / (double)(SpatialHash::gridSize << level);
		return (int)floor((float)(value * scale));
	}
}
