// =============================================================================
// Globals_registryAndCaches.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Globals_registryAndCaches.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

struct GuidRegistry;
struct Registry;
struct Local_004eea30_Registry;

GuidRegistry* g_registry = 0;
void* g_contentProvider_00974d74 = 0;
void* g_materialCache = 0;
Local_004eea30_Registry* g_00972728 = 0;
unsigned char flag1 = 0;
unsigned char flag2 = 0;

extern "C" {
}
