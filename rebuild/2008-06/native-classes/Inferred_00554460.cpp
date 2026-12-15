// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: RBX::RunService::sub_00554460 (placeholder name for 00554460 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/RunStateOwner.h"

void RBX::RunService::sub_00554460()
{
    if (runThread)
        runThread->join();
}
