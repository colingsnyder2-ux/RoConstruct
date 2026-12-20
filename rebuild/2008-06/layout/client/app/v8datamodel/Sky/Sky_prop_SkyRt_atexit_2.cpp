// =============================================================================
// Sky_prop_SkyRt_atexit_2.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Sky/Sky_prop_SkyRt_atexit_2.cpp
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

// INFERRED: layout of BoundProp modeled as a file-local struct; object at 0x9746e0,
// pointer member at +0x18 (0x9746f8), vtable pointer at +0.
struct FakeBoundProp {
    const void* vtable;
    char pad[0x14];
    void* ptr;
};

extern FakeBoundProp prop_SkyRt_obj;
extern const char g_vtable_0080b730[];

extern "C" void fn_007fcd10(void);

#pragma comment(linker, "/alternatename:fn_007fcd10=??__F?prop_SkyRt@Sky@RBX@@2V?$BoundProp@VTextureId@RBX@@$00@Reflection@2@A@@YAXXZ")

extern "C" void fn_007fcd10(void)
{
    if (prop_SkyRt_obj.ptr)
        operator delete(prop_SkyRt_obj.ptr);
    prop_SkyRt_obj.vtable = g_vtable_0080b730;
}
