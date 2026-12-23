// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "leaves2008/Point2008.h"

namespace RBX
{
	Point::Point(Body* _body)
	    : numOwners(1),
	      body(_body ? _body : Body::getWorldBody()),
	      localPos(0, 0, 0),
	      worldPos(0, 0, 0),
	      force(0, 0, 0)
	{
	}
}
