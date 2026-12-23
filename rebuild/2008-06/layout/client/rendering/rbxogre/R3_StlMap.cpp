// =============================================================================
// R3_StlMap.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/R3_StlMap.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <map>
#include <string>
#include <utility>
typedef std::map<std::string, unsigned char> M1;
typedef std::map<unsigned short, unsigned char> M2;
M1::iterator r3Find(M1& m, const std::string& s) { return m.find(s); }

template class std::map<std::string, unsigned char>;
template struct std::pair<M2::iterator, bool>;
