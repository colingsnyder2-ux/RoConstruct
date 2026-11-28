// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" char g_0083be90[];   // INFERRED: unnamed global at 0x0083be90 in the original
extern "C" char g_0083beac[];   // INFERRED: unnamed global at 0x0083beac in the original
extern "C" char g_0083beb4[];   // INFERRED: unnamed global at 0x0083beb4 in the original
extern "C" char g_0083bec0[];   // INFERRED: unnamed global at 0x0083bec0 in the original
extern "C" char g_0083bed8[];   // INFERRED: unnamed global at 0x0083bed8 in the original
extern "C" char g_0083bee4[];   // INFERRED: unnamed global at 0x0083bee4 in the original
extern "C" char g_0083bef4[];   // INFERRED: unnamed global at 0x0083bef4 in the original
extern "C" char g_0083bf00[];   // INFERRED: unnamed global at 0x0083bf00 in the original
extern "C" char g_0083bf10[];   // INFERRED: unnamed global at 0x0083bf10 in the original
extern "C" char g_0083bf20[];   // INFERRED: unnamed global at 0x0083bf20 in the original
extern "C" char g_0083bf30[];   // INFERRED: unnamed global at 0x0083bf30 in the original
extern "C" char g_0083bf40[];   // INFERRED: unnamed global at 0x0083bf40 in the original
extern "C" char g_0083bf50[];   // INFERRED: unnamed global at 0x0083bf50 in the original
extern "C" char g_0083bf60[];   // INFERRED: unnamed global at 0x0083bf60 in the original
extern "C" char g_0083bf68[];   // INFERRED: unnamed global at 0x0083bf68 in the original
extern "C" char g_0083bf70[];   // INFERRED: unnamed global at 0x0083bf70 in the original
extern "C" char g_0083bf7c[];   // INFERRED: unnamed global at 0x0083bf7c in the original
extern "C" char g_00846144[];   // INFERRED: unnamed global at 0x00846144 in the original
extern "C" char g_00849e6c[];   // INFERRED: unnamed global at 0x00849e6c in the original
// INFERRED: class layout unknown (no header found); modeled as a raw dword array
// with a virtual-base-like vbtable at +0x134 and the complete-object flag as arg.

extern "C" int __stdcall fn_005d1fa0(int a1);
extern "C" int __cdecl fn_005d2760();

struct Local_005d31b0 {
    int data[257];
    Local_005d31b0(int complete);
};

extern "C" Local_005d31b0* __fastcall fn_005d31b0(Local_005d31b0* self, int unusedEdx, int complete)
{
    int* d = self->data;
    if (complete) {
        d[0x134 / 4] = ((int)&g_00849e6c);
        d[0x400 / 4] = ((int)&g_00846144);
    }
    fn_005d1fa0(0);
    d[0x1c / 4] = fn_005d2760();

    d[0x000 / 4] = ((int)&g_0083bf7c);
    d[0x010 / 4] = ((int)&g_0083bf70);
    d[0x014 / 4] = ((int)&g_0083bf68);
    d[0x020 / 4] = ((int)&g_0083bf60);
    d[0x024 / 4] = ((int)&g_0083bf50);
    d[0x044 / 4] = ((int)&g_0083bf40);
    d[0x064 / 4] = ((int)&g_0083bf30);
    d[0x084 / 4] = ((int)&g_0083bf20);
    d[0x0a4 / 4] = ((int)&g_0083bf10);
    d[0x0c4 / 4] = ((int)&g_0083bf00);
    d[0x130 / 4] = ((int)&g_0083bef4);
    d[0x1a0 / 4] = ((int)&g_0083bee4);
    d[0x1c0 / 4] = ((int)&g_0083bed8);
    d[0x1cc / 4] = ((int)&g_0083bec0);

    int* vb = (int*)d[0x134 / 4];
    *(int*)((char*)self + 0x134 + vb[1]) = ((int)&g_0083beb4);
    vb = (int*)d[0x134 / 4];
    *(int*)((char*)self + 0x134 + vb[2]) = ((int)&g_0083beac);
    vb = (int*)d[0x134 / 4];
    *(int*)((char*)self + 0x134 + vb[3]) = ((int)&g_0083be90);

    int off = ((int*)d[0x134 / 4])[1];
    *(int*)((char*)self + 0x130 + off) = off - 0x2b8;
    off = ((int*)d[0x134 / 4])[2];
    *(int*)((char*)self + 0x130 + off) = off - 0x2c0;
    off = ((int*)d[0x134 / 4])[3];
    *(int*)((char*)self + 0x130 + off) = off - 0x2c8;
    return self;
}
