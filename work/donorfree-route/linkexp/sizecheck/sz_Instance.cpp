// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "util/Object.h"
#include "v8tree/Instance.h"
char (*roc_sz)[sizeof(RBX::Instance)] = 1;
