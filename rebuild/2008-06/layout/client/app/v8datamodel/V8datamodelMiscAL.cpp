// =============================================================================
// V8datamodelMiscAL.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscAL.cpp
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

// 00568ea0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Camera.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sCamera>();

#include <math.h>

namespace G3D { class CoordinateFrame; }
namespace RBX {
class Math {
public:
    static void getHeadingElevation(const G3D::CoordinateFrame& cf, float& heading, float& elevation);
};
}

// INFERRED: layout from offsets only; object type unknown.
struct CamLike {
    char pad0[0x174];
    char frame[0x24];   // CoordinateFrame at +0x174
    float pos[3];       // +0x198
    char pad1[0x1c8 - 0x1a4];
    float focus[3];     // +0x1c8
};

extern "C" void __fastcall fn_005cc0c0(CamLike* self, int unusedEdx, float* heading, float* elevation, float* outDistance)
{
    RBX::Math::getHeadingElevation(*(const G3D::CoordinateFrame*)self->frame, *heading, *elevation);
    float dx = self->pos[0] - self->focus[0];
    float dy = self->pos[1] - self->focus[1];
    float dz = self->pos[2] - self->focus[2];
    *outDistance = (float)sqrt((double)(dx * dx + dy * dy + dz * dz));
}
