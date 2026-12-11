// =============================================================================
// Surfaces__AutoRecover_005ee210.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Surfaces__AutoRecover_005ee210.cpp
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

extern "C" char g_005ed620[];   // INFERRED: unnamed global at 0x005ed620 in the original
extern "C" char g_0097b11c[];   // INFERRED: unnamed global at 0x0097b11c in the original
struct Local_005ee210_Getter {
    virtual void slot0();
    virtual void slot1();
    virtual int get(int value);
};

struct Local_005ee210_EnumDesc {
    void convert(void* result, const int* value);
};

// INFERRED: callee types; real symbols are boost::call_once and a static enum descriptor accessor.
extern "C" void __cdecl fn_00557330(void (__cdecl* initializer)(), int* flag);
extern "C" Local_005ee210_EnumDesc* __cdecl fn_005ed5c0();
extern "C" void __cdecl fn_005ed620();

struct Local_005ee210_Self {
    char padding[28];
    Local_005ee210_Getter* getter;
};

extern "C" void* __fastcall fn_005ee210(Local_005ee210_Self* self, int unusedEdx, void* result, int value)
{
    volatile int state = 0;
    value = self->getter->get(value);
    fn_00557330(
        reinterpret_cast<void (__cdecl*)()>(((int)&g_005ed620)),
        reinterpret_cast<int*>(((int)&g_0097b11c)));
    Local_005ee210_EnumDesc* descriptor = fn_005ed5c0();
    descriptor->convert(result, &value);
    return result;
}
