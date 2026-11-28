// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" char g_0082e22c[];
extern "C" char g_0082e23c[];
extern "C" char g_0082e24c[];
extern "C" char g_0082e25c[];
extern "C" char g_0082e26c[];
extern "C" char g_0082e27c[];
extern "C" char g_0082e28c[];
extern "C" char g_0082e294[];
extern "C" char g_0082e29c[];
extern "C" char g_0082e2ac[];
extern "C" char g_0096c318[];
// INFERRED: vtable-slots-only object (0xc8 bytes). Target is __thiscall (ecx) and tail-jumps to 0x563b40, so the "cdecl" ABI guess comes from the jmp. A member function matches the server-verified analog.
struct Local_005640a0
{
    unsigned long data[50];
    void fn_005640a0();
    void fn_00563b40();
};

void Local_005640a0::fn_005640a0()
{
    data[0] = (unsigned)g_0082e2ac;
    data[4] = (unsigned)g_0082e29c;
    data[5] = (unsigned)g_0082e294;
    data[8] = (unsigned)g_0082e28c;
    data[9] = (unsigned)g_0082e27c;
    data[17] = (unsigned)g_0082e26c;
    data[25] = (unsigned)g_0082e25c;
    data[33] = (unsigned)g_0082e24c;
    data[41] = (unsigned)g_0082e23c;
    data[49] = (unsigned)g_0082e22c;
    *(unsigned long*)(unsigned)g_0096c318 = 0;
    fn_00563b40();
}
