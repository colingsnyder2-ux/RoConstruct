// =============================================================================
// AutoRecover_005ee4a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005ee4a0.cpp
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

#include <new>

extern "C" int fn_006a0920(int a1);
extern "C" void __cdecl fn_00557330(void (*)(), void*);
extern "C" void __cdecl fn_005ed620();
extern "C" void* __cdecl fn_005ed5c0();
extern "C" void* __cdecl fn_0059c7f0();

struct Local_005ee4a0_Base;

extern "C" void __fastcall fn_0056c650(Local_005ee4a0_Base* self, int unusedEdx,
                                       void* cls, void* type,
                                       unsigned int a, unsigned int b,
                                       unsigned int flags);
// INFERRED: PropertyDescriptor destructor used for unwinding
extern "C" void __fastcall fn_0056c6b0(Local_005ee4a0_Base* self, int unusedEdx);

struct Local_005ee4a0_Base {
    unsigned int vtable;
    unsigned int data[5];
    Local_005ee4a0_Base(void* cls, void* type, unsigned int a, unsigned int b,
                        unsigned int flags)
    {
        fn_0056c650(this, 0, cls, type, a, b, flags);
    }
    ~Local_005ee4a0_Base()
    {
        fn_0056c6b0(this, 0);
    }
};

struct Local_005ee4a0_Enum : Local_005ee4a0_Base {
    void* descriptor;
    Local_005ee4a0_Enum(void* cls, void* type, unsigned int a, unsigned int b,
                        unsigned int flags)
        : Local_005ee4a0_Base(cls, type, a, b, flags), descriptor(type) {}
};

struct Local_005ee4a0_Binding {
    unsigned int vtable;
    unsigned int getter;
    unsigned int setter;
    Local_005ee4a0_Binding(unsigned int g, unsigned int s)
        : vtable(0x83fdc8), getter(g), setter(s) {}
};

struct Local_005ee4a0 : Local_005ee4a0_Enum {
    Local_005ee4a0_Binding* binding;
    Local_005ee4a0(unsigned int a, unsigned int b, unsigned int getter,
                   unsigned int setter, unsigned int flags)
        : Local_005ee4a0_Enum(
              fn_0059c7f0(),
              (fn_00557330(fn_005ed620, reinterpret_cast<void*>(0x97b11c)),
               fn_005ed5c0()),
              a, b, flags)
    {
        vtable = 0x840104;
        binding = new Local_005ee4a0_Binding(getter, setter);
    }
};

extern "C" Local_005ee4a0* __fastcall fn_005ee4a0(Local_005ee4a0* self, int unusedEdx,
                                                  unsigned int a1, unsigned int a2,
                                                  unsigned int a3, unsigned int a4,
                                                  unsigned int a5)
{
    // INFERRED: constructor; arg order per disassembly (a1, a2, getter, setter, a5)
    return new (self) Local_005ee4a0(a1, a2, a3, a4, a5);
}
