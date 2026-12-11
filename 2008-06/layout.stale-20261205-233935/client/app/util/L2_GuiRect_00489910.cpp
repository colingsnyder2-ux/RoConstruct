// =============================================================================
// L2_GuiRect_00489910.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/L2_GuiRect_00489910.cpp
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

#include "util/Rect.h"
#include <intrin.h>
struct NativeGuiRect {
 char prefix[0x1c8]; short x0,y0,x1,y1;
 RBX::Rect getRect()const;
};
RBX::Rect NativeGuiRect::getRect()const {
 const G3D::Vector2 low((float)x0,(float)y0);
 const G3D::Vector2 high((float)x1,(float)y1);
 return RBX::Rect(low,high);
}
