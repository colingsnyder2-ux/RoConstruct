// =============================================================================
// BrickColor__BrickColorMapSingleton.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/BrickColor__BrickColorMapSingleton.cpp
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

#include "v8datamodel/BrickColor.h"

namespace RBX
{
BrickColor::BrickMap& BrickColor::BrickMap::singleton()
{
    static BrickMap map;
    return map;
}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::BrickColor> >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<enum RBX::BrickColor::Number const ,G3D::Color4> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<enum RBX::BrickColor::Number const ,G3D::Color4uint8> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<enum RBX::BrickColor::Number const ,int> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<enum RBX::BrickColor::Number const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >;
template class std::_Vector_val<RBX::BrickColor,std::allocator<RBX::BrickColor> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<enum RBX::BrickColor::Number,G3D::Color4,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,G3D::Color4> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<enum RBX::BrickColor::Number,G3D::Color4uint8,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,G3D::Color4uint8> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<enum RBX::BrickColor::Number,int,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,int> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<enum RBX::BrickColor::Number,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >,0> >::_Node *>;
template class std::map<enum RBX::BrickColor::Number,G3D::Color4,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,G3D::Color4> > >;
template class std::map<enum RBX::BrickColor::Number,int,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,int> > >;
