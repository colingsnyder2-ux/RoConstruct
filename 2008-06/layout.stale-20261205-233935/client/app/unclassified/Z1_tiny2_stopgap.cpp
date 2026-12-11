// =============================================================================
// Z1_tiny2_stopgap.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Z1_tiny2_stopgap.cpp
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

#include <windows.h>
struct V3Z1 { float x, y, z; };
struct LtZ1_004d6f80 { char pad[0x270]; V3Z1 top; V3Z1 getTop() const; };  // INFERRED: Color3 at +0x270 per asm
V3Z1 LtZ1_004d6f80::getTop() const { V3Z1 r; r.x = top.x; r.y = top.y; r.z = top.z; return r; }
struct CamZ1_005cc000 { char pad[0x1d8]; int mode; void alwaysMode(); };    // INFERRED: int field +0x1d8 per asm
void CamZ1_005cc000::alwaysMode() { mode = 0; }
struct RectZ1_006f7a90 : RECT { RectZ1_006f7a90(); };
RectZ1_006f7a90::RectZ1_006f7a90() { ::SetRectEmpty(this); }
