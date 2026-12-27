// VisualEngine.cpp
// Defines the submesh name registry and a few shared globals and COM IDs.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "OgreRbx/VisualEngine2008.h"
#include <boost/thread/recursive_mutex.hpp>

namespace Ogre
{
	// INFERRED: map base, zero-initialized counter and recursive mutex from constructor 0054abe0.
	struct SubMeshRegistry : SubMeshNames
	{
		int count;
		boost::recursive_mutex mutex;

		SubMeshRegistry() { count = 0; }
	};

	SubMeshNames* subMeshNames;
	boost::once_flag subMeshNamesOnce = BOOST_ONCE_INIT;

	void initializeSubMeshNames()
	{
		subMeshNames = new SubMeshRegistry;
	}
}

bool g_cachedInit = false;
void* g_cachedResult = 0;
extern const GUID g_clsid = {0xd7b70ee0, 0x4340, 0x11cf, {0xb0, 0x63, 0x00, 0x20, 0xaf, 0xc2, 0xcd, 0x35}};
extern const GUID g_iid = {0xb3a6f3e0, 0x2b43, 0x11cf, {0xa2, 0xde, 0x00, 0xaa, 0x00, 0xb9, 0x33, 0x56}};
