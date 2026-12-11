// =============================================================================
// NameConstants2008B.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/NameConstants2008B.cpp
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

namespace RBX
{
extern const char sDebugSettings[];       const char sDebugSettings[] = "DebugSettings";             // 0082dfb8
extern const char sBackpackItem[];        const char sBackpackItem[] = "BackpackItem";               // 0083a730
extern const char sHopperBin[];           const char sHopperBin[] = "HopperBin";                     // 0083a740
extern const char sStarterPackService[];  const char sStarterPackService[] = "StarterPack";          // 0083a74c
extern const char sLegacyHopperService[]; const char sLegacyHopperService[] = "Hopper";              // 0083a758
extern char sScriptContext[];             char sScriptContext[] = "ScriptContext";                   // 0094c440
}
