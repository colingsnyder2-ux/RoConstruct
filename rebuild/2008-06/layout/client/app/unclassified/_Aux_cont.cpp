// =============================================================================
// Inferred_005ad270.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Inferred_005ad270.cpp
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

// INFERRED: RBX::Reflection::Value::sub_005ad270 (placeholder name for 005ad270 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/type.h"

RBX::Reflection::Value& RBX::Reflection::Value::sub_005ad270(const std::vector<RBX::Reflection::Value>& v)
{
    _type = &RBX::Reflection::Type::singleton<std::vector<RBX::Reflection::Value> >();
    value = v;
    return *this;
}
