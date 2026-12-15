// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source /FIwinsock2.h
// 004aaee0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "ProfiledRakPeer.h"
#include "util/Profiling.h"

#pragma inline_depth(0)
bool ProfiledRakPeer::RunUpdateCycle()
{
    RBX::Profiling::Mark mark(*profiler, false);
    return RakPeer::RunUpdateCycle();
}
#pragma inline_depth()
