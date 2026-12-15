// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_V3
// 005a6620: Creatable<Instance>::create<WorkspaceStatsItem, Workspace*, World*, RunService*> (3-argument overload the
// read-only util/Object.h lacks; the scratch copy _scratch_V3/util/Object.h adds it). Explicit instantiation.
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Stats.h"
namespace RBX {
	template boost::shared_ptr<WorkspaceStatsItem>
		Creatable<Instance>::create<WorkspaceStatsItem, Workspace*, World*, RunService*>(Workspace*, World*, RunService*);
}
