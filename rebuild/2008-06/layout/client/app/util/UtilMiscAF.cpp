// =============================================================================
// TmplInst_00561490.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/TmplInst_00561490.cpp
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
#include <set>
#include <list>
#include <vector>
#include <string>
#include <algorithm>
#include <functional>
#include <memory>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "util/NativeContentProvider.h"
#include "util/Object.h"

template std::_List_nod<RBX::ContentRequest,std::allocator<RBX::ContentRequest> >::_Node * std::list<RBX::ContentRequest,std::allocator<RBX::ContentRequest> >::_Buynode(
    std::_List_nod<RBX::ContentRequest,std::allocator<RBX::ContentRequest> >::_Node *,
    std::_List_nod<RBX::ContentRequest,std::allocator<RBX::ContentRequest> >::_Node *,
    RBX::ContentRequest const &);
