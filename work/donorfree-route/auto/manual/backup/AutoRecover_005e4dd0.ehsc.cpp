// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" void* fn_006a0920(unsigned int size);
extern "C" int __fastcall fn_005e42b0(void* self, int unusedEdx, void* a1);
void __cdecl operator delete(void*);

// INFERRED: unknown globals are vtable addresses; declared as opaque externs
extern "C" char g_0083e17c[];
extern "C" char g_0083f5b4[];
extern "C" char g_0083f5a8[];
extern "C" char g_0083f5a0[];
extern "C" char g_0083f598[];
extern "C" char g_0083f588[];
extern "C" char g_0083f578[];
extern "C" char g_0083f568[];
extern "C" char g_0083f558[];
extern "C" char g_0083f548[];
extern "C" char g_0083f538[];
extern "C" char g_0083f520[];

namespace RBX {
struct RotateJoint {
    unsigned int words[49];
    RotateJoint();
};
}

struct Connector : RBX::RotateJoint {
    float value;
    // INFERRED: class-level allocation routes to the original allocator func_006a0920
    static void* operator new(unsigned int n) { return fn_006a0920(n); }
    Connector() : RBX::RotateJoint(), value(0.0f) {
        words[0] = (unsigned int)g_0083e17c;
    }
};

struct Factory {
    unsigned int words[77];
    // INFERRED: base-constructor helper func_005e42b0 called as a true __thiscall
    // (no edx setup); bound at link time to the fastcall C-linkage symbol.
    int fn_005e42b0(void* a1);
};

// INFERRED: thiscall(ecx, 1 stack arg) is ABI-compatible with fastcall(ecx, dummy edx, 1 stack arg)
#pragma comment(linker, "/alternatename:?fn_005e42b0@Factory@@QAEHPAX@Z=@fn_005e42b0@12")

extern "C" Factory* __fastcall fn_005e4dd0(Factory* self, int unusedEdx)
{
    Connector* c = new Connector;
    self->fn_005e42b0(c);
    self->words[0]  = (unsigned int)g_0083f5b4;
    self->words[4]  = (unsigned int)g_0083f5a8;
    self->words[5]  = (unsigned int)g_0083f5a0;
    self->words[8]  = (unsigned int)g_0083f598;
    self->words[9]  = (unsigned int)g_0083f588;
    self->words[17] = (unsigned int)g_0083f578;
    self->words[25] = (unsigned int)g_0083f568;
    self->words[33] = (unsigned int)g_0083f558;
    self->words[41] = (unsigned int)g_0083f548;
    self->words[49] = (unsigned int)g_0083f538;
    self->words[76] = (unsigned int)g_0083f520;
    return self;
}
