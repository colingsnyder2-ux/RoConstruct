// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" int fn_006a0920(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern "C" int __fastcall fn_005e41d0(void* self, int unusedEdx, int a1);
extern "C" void __fastcall fn_00645a70(void* self, int unusedEdx);

void* __cdecl operator new(unsigned int);

// Vtable symbols of unknown names.
extern "C" char g_0083e13c[];
extern "C" char g_0083f4dc[];
extern "C" char g_0083f4d0[];
extern "C" char g_0083f4c8[];
extern "C" char g_0083f4c0[];
extern "C" char g_0083f4b0[];
extern "C" char g_0083f4a0[];
extern "C" char g_0083f490[];
extern "C" char g_0083f480[];
extern "C" char g_0083f470[];
extern "C" char g_0083f460[];
extern "C" char g_0083f448[];

// INFERRED: RotateJoint-derived object of size 0xc8 (derived vtable, float at 0xc4)
struct RotateJointDerived {
    void* words[49];
    float value;
    RotateJointDerived() {
        fn_00645a70(this, 0);
        value = 0.0f;
        words[0] = g_0083e13c;
    }
};

// INFERRED: factory-like object with multiple vtables, size 0x134
struct Factory {
    void* words[77];
};

extern "C" Factory* __fastcall fn_005e4c60(Factory* self, int unusedEdx)
{
    fn_005e41d0(self, 0, (int)new RotateJointDerived);
    self->words[0]  = g_0083f4dc;
    self->words[4]  = g_0083f4d0;
    self->words[5]  = g_0083f4c8;
    self->words[8]  = g_0083f4c0;
    self->words[9]  = g_0083f4b0;
    self->words[17] = g_0083f4a0;
    self->words[25] = g_0083f490;
    self->words[33] = g_0083f480;
    self->words[41] = g_0083f470;
    self->words[49] = g_0083f460;
    self->words[76] = g_0083f448;
    return self;
}
