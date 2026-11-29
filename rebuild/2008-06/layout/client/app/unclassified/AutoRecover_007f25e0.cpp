// =============================================================================
// AutoRecover_007f25e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f25e0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <limits>

// INFERRED: this is the static initializer for a G3D Vector3 constant
// (Vector3::inf) built from three inlined calls to G3D::inf().
// inf() holds a function-local static, which explains the repeated guard
// checks on the one guard bit at 0x96f020.
// INFERRED: the three destination floats are the x/y/z members of a global
// Vector3 at 0x973834.
extern float g_00973834;
extern float g_00973838;
extern float g_0097383c;

static inline double g3d_inf()
{
    static double i = std::numeric_limits<double>::infinity();
    return i;
}

extern "C" void fn_007f25e0()
{
    float x = (float)g3d_inf();
    float y = (float)g3d_inf();
    float z = (float)g3d_inf();
    g_00973834 = x;
    g_00973838 = y;
    g_0097383c = z;
}
