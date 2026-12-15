// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 007ad9b0 (27 B): round a size up to a power of two, minimum 2 (RenderNew::Material unit; argument in ecx, so
// a __fastcall free function). Name INFERRED from the body (no donor counterpart).
int __fastcall roundUpToPowerOfTwo(int value)
{
    if (value < 2)
        return 2;
    int result = 1;
    if (value > result) {
        do
            result += result;
        while (result < value);
    }
    return result;
}
