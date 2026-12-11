// =============================================================================
// AutoRecover_00637540.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AutoRecover_00637540.cpp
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

// INFERRED: The supplied analog is empty. This draft is unverified and does
// not establish byte-exact code generation.
extern "C" RBX::Reflection::BoundProp<std::string, 1>* __fastcall
fn_00637540(
    RBX::Reflection::BoundProp<std::string, 1>* self,
    int unusedEdx,
    const char* name,
    const char* category,
    int member,
    int changed,
    int changedAdjustment,
    RBX::Reflection::PropertyDescriptor::Functionality flags)
{
    typedef RBX::StringValue Value;
    typedef std::string Value::* Member;
    typedef void (Value::*Changed)(const RBX::Reflection::PropertyDescriptor&);

    __assume(self != 0);
    return new (self) RBX::Reflection::BoundProp<std::string, 1>(
        name, category, *reinterpret_cast<Member*>(&member),
        *reinterpret_cast<Changed*>(&changed), flags);
}
