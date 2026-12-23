// =============================================================================
// MarshalWindowGlobals.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/MarshalWindowGlobals.cpp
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

#include "util/MarshalWindow.h"
#include <map>

namespace RBX
{
std::map<DWORD, CMarshalWindow*> marshalWindows;
ATL::CCriticalSection marshalRegistryLock;
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<unsigned long const ,RBX::CMarshalWindow *> > >;
template class std::_Tmap_traits<unsigned long,RBX::CMarshalWindow *,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,RBX::CMarshalWindow *> >,0>;
template class std::_Tree<std::_Tmap_traits<unsigned long,RBX::CMarshalWindow *,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,RBX::CMarshalWindow *> >,0> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<unsigned long,RBX::CMarshalWindow *,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,RBX::CMarshalWindow *> >,0> >::_Node *>;
template class std::allocator<std::pair<unsigned long const ,RBX::CMarshalWindow *> >;
template class std::map<unsigned long,RBX::CMarshalWindow *,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,RBX::CMarshalWindow *> > >;
