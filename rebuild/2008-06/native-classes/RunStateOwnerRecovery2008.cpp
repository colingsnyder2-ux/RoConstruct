// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/std-noinline-string
// 2008-06 RunService::stop (00554460, 16 B, inactive): joins the run thread (boost::thread::join 005a6850) when RunService::runThread (+0x27c) is set.
// Owner of RunService::stop: Exact_RunService_stop.cpp (server 100%). Duplicate definition removed from this unit.
#include "util/RunStateOwner.h"
