// =============================================================================
// AutoRecover_0064e390.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0064e390.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

extern "C" char g_0084b2f0[];   // INFERRED: unnamed global at 0x0084b2f0 in the original
extern "C" char g_0084b2f8[];   // INFERRED: unnamed global at 0x0084b2f8 in the original
#include <new>

extern "C" int __cdecl fn_00583f40();
extern "C" int __cdecl fn_005fe7f0();
extern "C" void __cdecl fn_006a067a(void *);

// INFERRED: local types, real class names unknown
struct Local_0064e390_Owner
{
    void *p;
    ~Local_0064e390_Owner()
    {
        if (p)
            fn_006a067a(p);
    }
    void *release()
    {
        void *q = p;
        p = 0;
        return q;
    }
};

extern "C" Local_0064e390_Owner __cdecl fn_0064e220(int, int, int);

struct Local_0064e390_Base;
extern "C" void __fastcall fn_0056c650(Local_0064e390_Base *self, int unusedEdx, int, int, int, int, int);

struct Local_0064e390_Base
{
    unsigned long words[7];
    Local_0064e390_Base(int a, int b, int f)
    {
        int first = fn_00583f40();
        int second = fn_005fe7f0();
        fn_0056c650(this, 0, second, first, a, b, f);
    }
    ~Local_0064e390_Base();
};

struct Local_0064e390_S : Local_0064e390_Base
{
    void *value;
    // INFERRED: class-specific placement new without null check
    static void *operator new(unsigned int, void *p) { return p; }
    Local_0064e390_S(int a, int b, int c, int d, int e, int f)
        : Local_0064e390_Base(a, b, f)
    {
        words[0] = ((int)&g_0084b2f8);
        words[6] = ((int)&g_0084b2f0);
        value = fn_0064e220(c, d, e).release();
    }
};

extern "C" Local_0064e390_S * __fastcall fn_0064e390(Local_0064e390_S *self, int unusedEdx,
                                                     int a, int b, int c, int d, int e, int f)
{
    return new (self) Local_0064e390_S(a, b, c, d, e, f);
}
