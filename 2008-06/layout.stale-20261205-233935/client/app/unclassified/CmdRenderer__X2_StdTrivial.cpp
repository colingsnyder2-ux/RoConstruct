// =============================================================================
// CmdRenderer__X2_StdTrivial.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CmdRenderer__X2_StdTrivial.cpp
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

#include <map>
#include <limits>
#include <functional>
struct X2Chunk { bool operator<(const X2Chunk&) const; };  // INFERRED: 005424e0 calls an out-of-line compare (WeakReferenceCountedPointer<Chunk> operator<)
bool (std::less<X2Chunk>::*x2_less)(const X2Chunk&, const X2Chunk&) const = &std::less<X2Chunk>::operator();
typedef std::map<unsigned short, int> X2Map;
X2Map::iterator (X2Map::*x2_begin)() = &X2Map::begin;
