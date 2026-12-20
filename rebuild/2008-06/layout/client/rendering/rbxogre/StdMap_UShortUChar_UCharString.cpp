// =============================================================================
// StdMap_UShortUChar_UCharString.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/StdMap_UShortUChar_UCharString.cpp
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
#include <string>
#include <list>
namespace RBX { struct HistoryRecord; }
typedef std::map<unsigned short, unsigned char> M1;
typedef std::map<unsigned char, std::string> M2;
bool rbx_sg_less(int a, int b) { return std::less<int>()(a, b); }
M1::iterator rbx_sg_begin(M1& m) { return m.begin(); }
void rbx_sg_inc(M2::const_iterator& i) { ++i; }
bool rbx_sg_leq(const std::list<RBX::HistoryRecord*>::const_iterator& a, const std::list<RBX::HistoryRecord*>::const_iterator& b) { return a != b; }
