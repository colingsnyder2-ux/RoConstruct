// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// RBX::ContactManager::createContact 0060d770 as its own unit, no afx prelude (body identical to ContactUnit2008Manager.cpp, exact at 0060d770).
#include <algorithm>
#include "v8world/ContactManager2008.h"
#include "v8world/Contact2008.h"
#include "leaves2008/BlockBlockContact2008.h"
#include "v8world/Geometry2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/World2008.h"

namespace RBX
{
	Contact* ContactManager::createContact(Primitive* p0, Primitive* p1)
	{
		Geometry::GeometryType type0 = p0->getGeometry()->getGeometryType();
		Geometry::GeometryType type1 = p1->getGeometry()->getGeometryType();

		if (type0 > type1)
			std::swap(p0, p1);

		type0 = p0->getGeometry()->getGeometryType();
		type1 = p1->getGeometry()->getGeometryType();

		switch (type0)
		{
		case Geometry::GEOMETRY_BALL:
			switch (type1)
			{
			case Geometry::GEOMETRY_BALL:
				return new BallBallContact(p0, p1);
			case Geometry::GEOMETRY_BLOCK:
				return new BallBlockContact(p0, p1);
			}
		case Geometry::GEOMETRY_BLOCK:
			return new BlockBlockContact(p0, p1);
		default:
			return NULL;
		}
	}
}
