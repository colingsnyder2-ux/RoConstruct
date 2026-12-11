// =============================================================================
// Stl_0041d500.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Stl_0041d500.cpp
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

#include "v8datamodel/HistoryRecord.h"
typedef std::_Tree_nod<std::_Tmap_traits<const RBX::Reflection::PropertyDescriptor*, RBX::Reflection::Value, std::less<const RBX::Reflection::PropertyDescriptor*>, std::allocator<std::pair<const RBX::Reflection::PropertyDescriptor* const, RBX::Reflection::Value> >, false> > TN;
struct Acc : TN { typedef TN::_Node N; }; // _Node is protected
typedef Acc::N N;
template N* std::_Allocate<N>(size_t, N*);
