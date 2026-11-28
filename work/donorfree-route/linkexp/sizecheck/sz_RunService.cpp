// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "util/Object.h"
#include "util/RunStateOwner.h"
char (*roc_sz)[sizeof(RBX::RunService)] = 1;
