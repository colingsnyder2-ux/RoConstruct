// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "CPropGrid.h"
#include "v8datamodel/DataModel.h"
#include <algorithm>
#include <functional>

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Tree<std::_Tset_traits<CPropGrid::Item *,std::less<CPropGrid::Item *>,
    std::allocator<CPropGrid::Item *>,0> >;
template class std::allocator<std::_Tree_nod<std::_Tset_traits<CPropGrid::Item *,std::less<CPropGrid::Item *>,
    std::allocator<CPropGrid::Item *>,0> >::_Node *>;

template class CArray<CXTPPropertyGridItem *,CXTPPropertyGridItem *>;
template class CMap<unsigned int,unsigned int,int,int &>;
template class std::_Container_base_aux_alloc_real<std::allocator<CPropGrid::Item *> >;
template class std::_Vector_const_iterator<CPropGrid::Item *,std::allocator<CPropGrid::Item *> >;
template class std::_Vector_iterator<CPropGrid::Item *,std::allocator<CPropGrid::Item *> >;
template class std::vector<CPropGrid::Item *,std::allocator<CPropGrid::Item *> >;
