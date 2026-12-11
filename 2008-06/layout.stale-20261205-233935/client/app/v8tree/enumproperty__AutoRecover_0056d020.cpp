// =============================================================================
// enumproperty__AutoRecover_0056d020.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/enumproperty__AutoRecover_0056d020.cpp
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

// INFERRED: type_info object at 0x946340 for the Tuple type.
extern "C" const char g_00946340[];

// INFERRED: file-local stand-in for RBX::Reflection::Type; ctor (0x56bd90) and dtor
// (reached through the atexit stub at 0x7fd2e0) are external.
struct Local_0056d020
{
    unsigned char data[16];
    Local_0056d020(const char* name, const void* typeInfo);
    ~Local_0056d020();
};

extern "C" const Local_0056d020* fn_0056d020()
{
    static Local_0056d020 instance("Tuple", g_00946340);
    return &instance;
}
