// =============================================================================
// BrickMesh__AutoRecover_004dd7d0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/BrickMesh__AutoRecover_004dd7d0.cpp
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

#include <vector>

// INFERRED: Ogre::Vector3 is three floats (12-byte stride in the disassembly)
namespace Ogre { struct Vector3 { float x, y, z; }; }

// std::vector<Ogre::Vector3>::reserve(size_t) instance (MSVC 2008 layout: proxy at +4, first at +0xc)
extern "C" void __fastcall fn_004dd7d0(std::vector<Ogre::Vector3>* self, int unusedEdx, unsigned int n)
{
    self->reserve(n);
}
