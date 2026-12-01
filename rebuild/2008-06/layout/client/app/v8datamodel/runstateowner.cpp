// =============================================================================
// AutoRecover_00554880.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AutoRecover_00554880.cpp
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

#include "v8datamodel/DataModel.h"

namespace RBX { double getRealTime(); }

// INFERRED: owner class unknown; only the float at +0x1c0 and double at +0x1c8 are touched.
struct Fn554880Self {
    char pad[0x1c0];
    float step;
    int pad2;
    double elapsed;
};

extern "C" int __fastcall fn_00578e50(const RBX::DataModel* self, int unusedEdx, float a1);

extern "C" void __fastcall fn_00554880(Fn554880Self* self, int unusedEdx, boost::shared_ptr<const RBX::DataModel> dm)
{
    double start = RBX::getRealTime();
    {
        RBX::DataModel::Lock lock(dm);
        fn_00578e50(dm.get(), 0, self->step);
        self->elapsed = RBX::getRealTime() - start;
    }
}
