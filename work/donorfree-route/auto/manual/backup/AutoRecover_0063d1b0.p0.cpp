// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" char g_00846144[];   // INFERRED: unnamed global at 0x00846144 in the original
extern "C" char g_00849d14[];   // INFERRED: unnamed global
extern "C" char g_00849d30[];   // INFERRED: unnamed global
extern "C" char g_00849d38[];   // INFERRED: unnamed global
extern "C" char g_00849d44[];   // INFERRED: unnamed global
extern "C" char g_00849d5c[];   // INFERRED: unnamed global
extern "C" char g_00849d68[];   // INFERRED: unnamed global
extern "C" char g_00849d78[];   // INFERRED: unnamed global
extern "C" char g_00849d84[];   // INFERRED: unnamed global
extern "C" char g_00849d94[];   // INFERRED: unnamed global
extern "C" char g_00849da4[];   // INFERRED: unnamed global
extern "C" char g_00849db4[];   // INFERRED: unnamed global
extern "C" char g_00849dc4[];   // INFERRED: unnamed global
extern "C" char g_00849dd4[];   // INFERRED: unnamed global
extern "C" char g_00849de4[];   // INFERRED: unnamed global
extern "C" char g_00849dec[];   // INFERRED: unnamed global
extern "C" char g_00849df4[];   // INFERRED: unnamed global
extern "C" char g_00849e04[];   // INFERRED: unnamed global
extern "C" char g_00849e6c[];   // INFERRED: unnamed global
extern "C" int __stdcall fn_0063c650(int a1);
extern "C" int fn_005c3a40();

// INFERRED: layout-only struct, real class unknown
struct Local_0063d1b0_Base {
    int data[257];
    Local_0063d1b0_Base(int) { fn_0063c650(0); }
    // INFERRED: inline destructor body only exists to give the ctor an EH unwind frame
    ~Local_0063d1b0_Base() { data[0] = 0; }
};

struct Local_0063d1b0 : Local_0063d1b0_Base {
    Local_0063d1b0(int complete);
};

Local_0063d1b0::Local_0063d1b0(int complete)
    : Local_0063d1b0_Base(complete
        ? (data[0x134 / 4] = (int)&g_00849e6c,
           data[0x400 / 4] = (int)&g_00846144, 0)
        : 0)
{
    data[0x1c / 4] = fn_005c3a40();

    data[0x000 / 4] = ((int)&g_00849e04);
    data[0x010 / 4] = ((int)&g_00849df4);
    data[0x014 / 4] = ((int)&g_00849dec);
    data[0x020 / 4] = ((int)&g_00849de4);
    data[0x024 / 4] = ((int)&g_00849dd4);
    data[0x044 / 4] = ((int)&g_00849dc4);
    data[0x064 / 4] = ((int)&g_00849db4);
    data[0x084 / 4] = ((int)&g_00849da4);
    data[0x0a4 / 4] = ((int)&g_00849d94);
    data[0x0c4 / 4] = ((int)&g_00849d84);
    data[0x130 / 4] = ((int)&g_00849d78);
    data[0x1a0 / 4] = ((int)&g_00849d68);
    data[0x1c0 / 4] = ((int)&g_00849d5c);
    data[0x1cc / 4] = ((int)&g_00849d44);

    *(int*)((char*)this + 0x134 + ((int*)data[0x134 / 4])[1]) = ((int)&g_00849d38);
    *(int*)((char*)this + 0x134 + ((int*)data[0x134 / 4])[2]) = ((int)&g_00849d30);
    *(int*)((char*)this + 0x134 + ((int*)data[0x134 / 4])[3]) = ((int)&g_00849d14);

    int offset = ((int*)data[0x134 / 4])[1];
    *(int*)((char*)this + 0x130 + offset) = offset - 0x2b8;
    offset = ((int*)data[0x134 / 4])[2];
    *(int*)((char*)this + 0x130 + offset) = offset - 0x2c0;
    offset = ((int*)data[0x134 / 4])[3];
    *(int*)((char*)this + 0x130 + offset) = offset - 0x2c8;
}
