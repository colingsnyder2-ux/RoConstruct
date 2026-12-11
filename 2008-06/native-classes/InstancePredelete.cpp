// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native Instance::predelete() 0055b060 (private; static wrapper 0055b770 is in InstanceReadChild.cpp).
// Skeleton: donor tools/openrbx v8tree/Instance.cpp:518 (read for evidence), event order as InstanceSetParent2008.cpp.
#include "v8tree/Instance.h"
#include "v8tree/PropertyChanged.h"
#include "v8tree/InstanceEvents.h"
#include <algorithm>

namespace RBX
{
	struct ChildRemoved
	{
		boost::shared_ptr<Instance> child;
		ChildRemoved(Instance* value) : child(shared_from(value)) {}
	};

	// dedup: RBX::Instance::predelete defined in client_app_v8tree_Instance.cpp.obj
























}
