// =============================================================================
// NativeClassNames.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/NativeClassNames.cpp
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

namespace RBX {
extern const char sInstance[] = "Instance";
extern const char sSelection[];
const char sSelection[] = "Selection";   // 2008-06 .rdata string; const so ??_R0 names carry 3QBDB like the original (0082ec58)
extern char sTexture[]; // dedup: defined in client_app_v8datamodel_Decal.cpp.obj
extern const char sRunService[];
const char sRunService[] = "RunService";   // 2008-06 .rdata string; const so ??_R0 names carry 3QBDB like the original (0082d328)
}
