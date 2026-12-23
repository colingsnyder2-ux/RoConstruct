// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
