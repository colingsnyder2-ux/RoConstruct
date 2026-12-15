// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native Instance::setParent 0055a8f0 (inactive). Same shape as the 2007 donor Instance.cpp:420 (read for evidence only)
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
	// ChildRemoved payload as the other native headers declare it (an aggregate holding the child); built from the instance here.
	struct ChildRemoved
	{
		boost::shared_ptr<Instance> child;
		ChildRemoved(Instance* value) : child(shared_from(value)) {}
	};

	// setParent body removed: exact copy provided by SetParentFix2008.obj (server src/2008-06/0055a8f0.cpp, class-converted canonical mangling)
}
