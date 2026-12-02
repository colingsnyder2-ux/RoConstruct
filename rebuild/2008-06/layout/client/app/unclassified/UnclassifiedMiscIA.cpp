// =============================================================================
// AutoRecover_007f26a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f26a0.cpp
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

#include <stdlib.h>

namespace G3D
{
// INFERRED: minimal declaration; only the out-of-line default ctor is referenced
// (??0CoordinateFrame@G3D@@QAE@XZ at 0x4782d0).
class CoordinateFrame {
public:
    CoordinateFrame();
private:
    float storage[12];
};
}

// INFERRED: global G3D::CoordinateFrame object at 0x97386c
extern G3D::CoordinateFrame g_0097386c;
// INFERRED: exit-time destructor thunk for the global above (0x7fc640)
extern "C" void __cdecl fn_007fc640(void);

#pragma optimize("g", off)
extern "C" void fn_007f26a0(void)
{
    g_0097386c.G3D::CoordinateFrame::CoordinateFrame();
    atexit(fn_007fc640);
}
