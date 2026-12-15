// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: sub_007ad9b0 (placeholder name for 007ad9b0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"

int __fastcall sub_007ad9b0(int n)
{
    if (n < 2)
        return 2;
    int result = 1;
    while (result < n)
        result += result;
    return result;
}
