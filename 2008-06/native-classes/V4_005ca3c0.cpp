// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// EXACT 005ca3c0 nc_build 100.00 (was STOPGAP label)
float g_0081c3b8 = -1.0f; // INFERRED: pinned VA 0x0081c3b8 contains float -1.0f

struct S
{
    float f();
};

float S::f()
{
    if (*((unsigned char*)this + 6))
        return 1.0f;
    if (*((unsigned char*)this + 7))
        return g_0081c3b8;
    return 0.0f;
}
