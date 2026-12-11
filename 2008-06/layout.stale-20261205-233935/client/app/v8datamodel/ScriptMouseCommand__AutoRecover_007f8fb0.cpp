// =============================================================================
// ScriptMouseCommand__AutoRecover_007f8fb0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ScriptMouseCommand__AutoRecover_007f8fb0.cpp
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

#include <string>
#include <new>
#include <stdlib.h>

// INFERRED: global std::string at 0x97da68 literal fixed from the exe initializer; storage defined elsewhere
extern std::string g_0097dad4;

// INFERRED: atexit destructor stub for g_0097dad4 at 0x801470
extern "C" void __cdecl fn_00801450(void);

extern "C" void __cdecl fn_007f8fb0(void)
{
    new (&g_0097dad4) std::string("c01adorn");
    atexit(fn_00801450);
}
