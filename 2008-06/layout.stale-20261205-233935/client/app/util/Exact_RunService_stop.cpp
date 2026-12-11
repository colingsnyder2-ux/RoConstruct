// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/std-noinline-string /I{headers}/runservice-events
#include "util/RunStateOwner.h"
#include "v8datamodel/Workspace.h"

namespace RBX
{
    // Server match: 100% ?stop@RunService@@QAEXXZ
    void RunService::stop()
    {
        if (workspace)
            workspace->stop();
    }
}