// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// plus the two argument checks the 2008 exe makes first: parent == this and isAncestorOf(newParent) (005574d0 getFullName,
// G3D::format 00509b10, std::runtime_error 00409d50, throw 006a158c).
#include "v8tree/Instance.h"
#include "v8tree/PropertyChanged.h"
#include "v8tree/InstanceEvents.h"
#include <G3D/format.h>
#include <algorithm>
#include <stdexcept>

namespace RBX
{
	struct ChildRemoved
	{
		boost::shared_ptr<Instance> child;

		ChildRemoved(Instance* value) : child(shared_from(value)) {}
	};

}
