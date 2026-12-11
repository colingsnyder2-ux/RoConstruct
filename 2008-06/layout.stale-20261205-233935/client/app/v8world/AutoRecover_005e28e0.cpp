// =============================================================================
// AutoRecover_005e28e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/AutoRecover_005e28e0.cpp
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

#include "v8world/Joints2008.h"
#include "v8world/World2008.h"
#include "v8kernel/Kernel.h"

// INFERRED: RotateJoint::removeFromKernel is private in the headers, so it cannot be
// called from a free function. The same code at 0x645ad0 is reached through the
// fixed-name extern "C" helper instead. The declaration takes only the object
// pointer, so the compiler does not materialise an edx value before the call.
extern "C" void __fastcall fn_00645ad0(void* self);

// INFERRED: RotateVJoint has no user-declared destructor in the available
// headers, so its compiler-generated vector deleting destructor cannot be
// defined as a class member. It is written as a free function with the
// fixed naming convention instead.
// Body: call the base teardown (0x645ad0), then operator delete(this) if
// (flags & 1), then return this.
extern "C" void* __fastcall fn_005e28e0(RBX::RotateVJoint* self, int unusedEdx, unsigned int flags)
{
    fn_00645ad0((void*)self);
    if (flags & 1)
        operator delete((void*)self);
    return self;
}
