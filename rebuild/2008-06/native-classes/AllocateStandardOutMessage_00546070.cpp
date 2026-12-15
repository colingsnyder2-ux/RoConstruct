// native-flags: /Od /Ob0 /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// lane-bdiff3a: dedicated /Od instantiation TU for std::_Allocate<StandardOutMessage*>
// (target 00546070 is an /Od ebp-frame STL instantiation; provider COutputView.cpp
//  emits it optimized at /O2 = 36). Includes mirror provider TU headers.
#include "COutputView.h"
#include <deque>
#include <vector>

template class std::_Deque_iterator<RBX::StandardOutMessage, std::allocator<RBX::StandardOutMessage>, 1>;
template class std::_Deque_const_iterator<RBX::StandardOutMessage, std::allocator<RBX::StandardOutMessage>, 1>;
template class std::vector<RBX::StandardOutMessage*, std::allocator<RBX::StandardOutMessage*> >;
