// =============================================================================
// AppUnit5E4AssemblyTemplates.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AppUnit5E4AssemblyTemplates.cpp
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

#undef _RELEASEASSERT
#include <algorithm>
#include <G3D/Array.h>

namespace RBX
{
	class Edge;
	class MotorJoint;
}

typedef bool (*MotorJointLess)(const RBX::MotorJoint*, const RBX::MotorJoint*);

template void std::_Sort<RBX::MotorJoint**, int, MotorJointLess>(RBX::MotorJoint**, RBX::MotorJoint**, int, MotorJointLess);

template void G3D::Array<RBX::Edge*>::resize(int, bool);
template void G3D::Array<RBX::Edge*>::append(RBX::Edge* const&);
