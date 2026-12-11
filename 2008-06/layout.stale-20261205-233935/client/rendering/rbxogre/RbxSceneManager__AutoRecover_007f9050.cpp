// =============================================================================
// RbxSceneManager__AutoRecover_007f9050.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/RbxSceneManager__AutoRecover_007f9050.cpp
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

// INFERRED: constructor of std::string imported via IAT slot, called thiscall
typedef void (__thiscall *StrCtor)(void*, const char*);
extern StrCtor g_basic_string_ctor_802458;

// INFERRED: atexit thunk for the global string
extern "C" void fn_008014a0(void);
extern "C" int fn_006a17af(void (*)(void));

// INFERRED: global std::string storage at 0x97daf0, literal at 0x84d750
extern char g_0097daf0[];
extern const char g_0084d750[];

extern "C" void fn_007f9050(void)
{
    g_basic_string_ctor_802458(g_0097daf0, g_0084d750);
    fn_006a17af(fn_008014a0);
}
