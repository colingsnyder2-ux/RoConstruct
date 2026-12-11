// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" char g_00823ff8[];
extern "C" char g_00824008[];
extern "C" char g_00824018[];
extern "C" char g_00824028[];
extern "C" char g_00824038[];
extern "C" char g_00824048[];
extern "C" char g_00824058[];
extern "C" char g_00824060[];
extern "C" char g_00824068[];
extern "C" char g_00824074[];
extern "C" char g_009706d0[];

// INFERRED: object layout unknown; only vtable slots at the offsets the code writes are modeled.
// INFERRED: original is a __thiscall member (ecx = this, plain ret), so it is modeled as a member function, not a free __fastcall.
struct Local_004a9d00
{
    unsigned long data[50];
    void fn_004a9d00();
    void fn_004a9b70();
};

void Local_004a9d00::fn_004a9d00()
{
    data[0] = (unsigned)g_00824074;
    data[4] = (unsigned)g_00824068;
    data[5] = (unsigned)g_00824060;
    data[8] = (unsigned)g_00824058;
    data[9] = (unsigned)g_00824048;
    data[17] = (unsigned)g_00824038;
    data[25] = (unsigned)g_00824028;
    data[33] = (unsigned)g_00824018;
    data[41] = (unsigned)g_00824008;
    data[49] = (unsigned)g_00823ff8;
    *(unsigned long*)(unsigned)g_009706d0 = 0;
    fn_004a9b70();
}
