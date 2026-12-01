// =============================================================================
// Surfaces__AutoRecover_005ee970.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Surfaces__AutoRecover_005ee970.cpp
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

extern "C" char g_005ed690[];
extern "C" char g_0097b120[];
// INFERRED: layout from analog; self+0x1c is a getset object with vtable slot 3 (setValue).
struct Local_005ee970_Desc {
    bool __thiscall convertToValue(const void* name, int* out) const;
};

struct Local_005ee970_GetSet {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void setValue(void* instance, const int* value);
};

struct Local_005ee970_Self {
    char pad[0x1c];
    Local_005ee970_GetSet* getset;
};

extern "C" void __cdecl fn_00557330(void* a, void* b);
extern "C" Local_005ee970_Desc* __cdecl fn_005ed630();

extern "C" bool __fastcall fn_005ee970(Local_005ee970_Self* self, int unusedEdx, void* instance, const void* name)
{
    fn_00557330((void*)(unsigned)g_005ed690, (void*)(unsigned)g_0097b120);
    Local_005ee970_Desc* desc = fn_005ed630();
    int value;
    if (desc->convertToValue(name, &value)) {
        self->getset->setValue(instance, &value);
        return true;
    }
    return false;
}
