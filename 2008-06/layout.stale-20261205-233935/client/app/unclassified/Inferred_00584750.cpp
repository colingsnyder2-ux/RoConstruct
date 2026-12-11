// =============================================================================
// Inferred_00584750.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Inferred_00584750.cpp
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

// INFERRED: RBX::Reflection::Value::sub_00584750 (placeholder name for 00584750 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <G3D/CoordinateFrame.h>
#include "reflection/type.h"
#include "AppUnit49C_2008/Streaming2008.h"

RBX::Reflection::Value& RBX::Reflection::Value::sub_00584750(const G3D::CoordinateFrame& cf)
{
	_type = &Type::singleton<G3D::CoordinateFrame>();
	value = cf;
	return *this;
}
