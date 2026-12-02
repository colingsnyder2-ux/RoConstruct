// =============================================================================
// HumanoidMiscE.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/HumanoidMiscE.cpp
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

// INFERRED: sub_00643280 (placeholder name for 00643280 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "humanoid/HumanoidStates1.h"
#include "AppUnit664/HumanoidForceLimits.h"
#include "util/Name.h"

namespace RBX {

HUMAN::Landed* sub_00643280(Humanoid* humanoid)
{
    return new HUMAN::Landed(humanoid);
}

}

// INFERRED: 12-byte pointer-to-member representation (fn, this-adjust, vbtable index)
// passed by value for the getter and the setter.
struct MemFnRep {
    void* fn;
    int adj;
    int vbIndex;
};

// INFERRED: accessor code addresses in the original exe (never called here, only referenced).
extern "C" void fn_005d8b10(void);
extern "C" void fn_005dc600(void);

extern "C" int __fastcall fn_005da4e0(void* self, int unusedEdx, const char* name, const char* category,
                                      MemFnRep getter, MemFnRep setter, int flag);

namespace RBX {

// INFERRED: property descriptor object constructed in place; layout unknown.
struct PropTorsoDesc {
    char storage[64];
    __forceinline PropTorsoDesc() {
        MemFnRep getter = { (void*)&fn_005d8b10, (int)0xfffffeb4, 0 };
        MemFnRep setter = { (void*)&fn_005dc600, (int)0xfffffeb4, 0 };
        fn_005da4e0(this, (int)0xfffffeb4, "Torso", "Data", getter, setter, 1);
    }
    ~PropTorsoDesc() {}
};

PropTorsoDesc propTorso;

} // namespace RBX
