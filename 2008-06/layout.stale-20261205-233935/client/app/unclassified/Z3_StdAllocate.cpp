// =============================================================================
// Z3_StdAllocate.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Z3_StdAllocate.cpp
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

// the Cylinder/Head/PBB/Sphere MeshFactory maps). INFERRED: sizeof(node)==28 from the overflow test div 0x1c; the stand-in type is local.
#include <memory>
struct Z3Node_0041d500 { int a[7]; };
void* z3_use_0041d500(size_t n) { return std::_Allocate(n, (Z3Node_0041d500*)0); }
