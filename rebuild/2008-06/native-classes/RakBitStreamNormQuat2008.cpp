// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /FImalloc.h /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 2008-06 RakNet 3.0 BitStream::ReadNormQuat<float> 004a5f20 (read by DirectPhysicsReceiverPacket 004ca5c0): the 2008
// client's float instance follows the older RakNet 3.0 body of upstream BitStream_NoTemplate.cpp (w from sqrt(1 - x*x -
// y*y - z*z)). Inactive. PARKED: 466 B = target size; remaining diffs are the stack slot of the uninitialised sign bools
// (esp+0x24 vs 0x28) and the placement of the two w stores in the clamp tail. Rejected: NoTemplate float body (403 B), header
// template body (430 B), if (diff < 0) / <= 0 / 0.0f > diff / !(diff > 0) clamp spellings (all 466 B, same tail).
#include "BitStream.h"
#include <math.h>

namespace RakNet
{
	template<>
	bool BitStream::ReadNormQuat<float>(float &w, float &x, float &y, float &z)
	{
		bool cwNeg, cxNeg, cyNeg, czNeg;
		unsigned short cx,cy,cz;
		Read(cwNeg);
		Read(cxNeg);
		Read(cyNeg);
		Read(czNeg);
		Read(cx);
		Read(cy);
		if (!Read(cz))
			return false;

		x = cxNeg ? (float)-(cx/65535.0) : (float)(cx/65535.0);
		y = cyNeg ? (float)-(cy/65535.0) : (float)(cy/65535.0);
		z = czNeg ? (float)-(cz/65535.0) : (float)(cz/65535.0);
		float difference = 1.0 - x*x - y*y - z*z;
		if (difference < 0.0f)
			difference=0.0f;
		w = (float)(sqrt(difference));
		if (cwNeg)
			w=-w;
		return true;
	}
}
