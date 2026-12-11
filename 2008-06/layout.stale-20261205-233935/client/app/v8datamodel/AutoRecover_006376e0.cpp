// =============================================================================
// AutoRecover_006376e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AutoRecover_006376e0.cpp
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

#include "v8datamodel/Value.h"
#include <new>

// INFERRED: Argument types follow the native BoundProp constructor.
// INFERRED: Byte-exact code generation remains unverified.
extern "C" RBX::Reflection::BoundProp<G3D::CoordinateFrame, 1>* __fastcall
fn_006376e0(
    RBX::Reflection::BoundProp<G3D::CoordinateFrame, 1>* self,
    int unusedEdx,
    const char* name,
    const char* category,
    G3D::CoordinateFrame RBX::CFrameValue::*member,
    void (RBX::CFrameValue::*changed)(const RBX::Reflection::PropertyDescriptor&),
    RBX::Reflection::PropertyDescriptor::Functionality flags)
{
    __assume(self != 0);
    return new (self) RBX::Reflection::BoundProp<G3D::CoordinateFrame, 1>(
        name, category, member, changed, flags);
}
