// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "OgreRbx/GeometryCreate2008.h"

namespace Ogre
{
	GeometryContext* geometryContext;
	boost::once_flag geometryOnce = BOOST_ONCE_INIT;

	void initializeGeometryContext()
	{
		geometryContext = new GeometryContext;
	}
}
