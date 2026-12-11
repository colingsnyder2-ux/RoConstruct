// =============================================================================
// _Tree__TmplInst_00413d70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/_Tree__TmplInst_00413d70.cpp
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

// BLOCKED by core util/Handle.h: it declares `~InstanceHandle(void);` out of line (INFERRED header-gap row), while both
#ifdef NATIVE_INSTANCEHANDLE_IMPLICIT_DTOR
#include <map>
#include "util/Handle.h"

template std::_Tree<std::_Tmap_traits<RBX::InstanceHandle,int,std::less<RBX::InstanceHandle>,std::allocator<std::pair<RBX::InstanceHandle const ,int> >,0> >::iterator std::_Tree<std::_Tmap_traits<RBX::InstanceHandle,int,std::less<RBX::InstanceHandle>,std::allocator<std::pair<RBX::InstanceHandle const ,int> >,0> >::erase(std::_Tree<std::_Tmap_traits<RBX::InstanceHandle,int,std::less<RBX::InstanceHandle>,std::allocator<std::pair<RBX::InstanceHandle const ,int> >,0> >::const_iterator); // 00413d70
template void std::_Tree<std::_Tmap_traits<RBX::InstanceHandle,int,std::less<RBX::InstanceHandle>,std::allocator<std::pair<RBX::InstanceHandle const ,int> >,0> >::_Erase(std::_Tree<std::_Tmap_traits<RBX::InstanceHandle,int,std::less<RBX::InstanceHandle>,std::allocator<std::pair<RBX::InstanceHandle const ,int> >,0> >::_Nodeptr); // 00414370
#endif
