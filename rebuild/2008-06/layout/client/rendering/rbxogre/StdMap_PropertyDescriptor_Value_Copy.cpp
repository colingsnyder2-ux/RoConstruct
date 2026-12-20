// =============================================================================
// StdMap_PropertyDescriptor_Value_Copy.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/StdMap_PropertyDescriptor_Value_Copy.cpp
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
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/property.h"
#include "reflection/type.h"

template std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const *,RBX::Reflection::Value,std::less<RBX::Reflection::PropertyDescriptor const *>,std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,RBX::Reflection::Value> >,0> >::_Node * std::_Tree<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const *,RBX::Reflection::Value,std::less<RBX::Reflection::PropertyDescriptor const *>,std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,RBX::Reflection::Value> >,0> >::_Copy(
	std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const *,RBX::Reflection::Value,std::less<RBX::Reflection::PropertyDescriptor const *>,std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,RBX::Reflection::Value> >,0> >::_Node *,
	std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const *,RBX::Reflection::Value,std::less<RBX::Reflection::PropertyDescriptor const *>,std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const * const,RBX::Reflection::Value> >,0> >::_Node *);
