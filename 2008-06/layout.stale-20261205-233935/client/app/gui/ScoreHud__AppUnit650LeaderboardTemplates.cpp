// =============================================================================
// ScoreHud__AppUnit650LeaderboardTemplates.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/gui/ScoreHud__AppUnit650LeaderboardTemplates.cpp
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

#include "gui/ScoreHud.h"

template class std::map<RBX::Team*, std::vector<std::string> >;
template class std::_Tree<std::_Tmap_traits<RBX::Team*, std::vector<std::string>, std::less<RBX::Team*>,
	std::allocator<std::pair<RBX::Team* const, std::vector<std::string> > >, false> >;

template class std::map<std::string, int>;
template class std::_Tree<std::_Tmap_traits<std::string, int, std::less<std::string>,
	std::allocator<std::pair<const std::string, int> >, false> >;

template class std::map<std::string, std::map<std::string, int> >;
template class std::_Tree<std::_Tmap_traits<std::string, std::map<std::string, int>, std::less<std::string>,
	std::allocator<std::pair<const std::string, std::map<std::string, int> > >, false> >;

template class std::map<RBX::Team*, std::map<std::string, int> >;
template class std::_Tree<std::_Tmap_traits<RBX::Team*, std::map<std::string, int>, std::less<RBX::Team*>,
	std::allocator<std::pair<RBX::Team* const, std::map<std::string, int> > >, false> >;

template class std::vector<std::vector<std::string> >;

template std::string* std::_Find<std::string*, std::string>(std::string*, std::string*, const std::string&);
