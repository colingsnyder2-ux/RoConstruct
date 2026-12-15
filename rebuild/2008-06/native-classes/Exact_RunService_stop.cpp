// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/std-noinline-string /I{headers}/runservice-events
#include "util/RunStateOwner.h"
#include <boost/thread/thread.hpp>

namespace RBX
{
    // Server match: 100% ?stop@RunService@@QAEXXZ
    void RunService::stop()
    {
        // INFERRED: header places runThread at +0x27c; stop 00554460 joins it (see RunStateOwnerRecovery2008.cpp)
        if (runThread)
            runThread->join();
    }
}