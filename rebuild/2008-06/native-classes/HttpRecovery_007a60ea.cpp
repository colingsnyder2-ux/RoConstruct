// native-flags: /O2 /Ob2 /Oy- /GF /GS- /EHsc /MD /hotpatch /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 007a60ea (43 B, ret 4): bounds-checked element address of a 16-bit-element array (data +0, count +4); an
// out-of-range index raises STATUS_ARRAY_BOUNDS_EXCEEDED (0xC000008C) non-continuable. Function-map attributes it to
// util/http.cpp, but it is a statically linked ATL/XTP array helper (CXTIconHandle range). Names INFERRED from the body.
#include <windows.h>
struct Fn007a60eaArray16 {
    short* data;
    int count;
    short* elementAt(int index);
};
short* Fn007a60eaArray16::elementAt(int index)
{
    if (index >= 0 && index < count)
        return &data[index];
    RaiseException(0xC000008C, EXCEPTION_NONCONTINUABLE, 0, 0);
    __assume(0);   // INFERRED: target ends right after the RaiseException call (no epilogue)
}
