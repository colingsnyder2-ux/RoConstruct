// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0042d470 void __cdecl std::_Uninit_fill_n<class RBX::Reflection::Value *,unsigned int,class RBX::Reflection::Value,class std::allocator<class RBX::Reflection::Value> >(class RBX::Reflection::Value *,unsigned int,class RBX::Reflection::Value const &,class std::allocator<class RBX::Reflection::Value> &,struct std::_Nonscalar_ptr_iterator_tag,struct std::_Range_checked_iterator_tag) as its own unit (template mode, extract_fn.py; includes from ScoreHud.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/type.h"

template void std::_Uninit_fill_n<RBX::Reflection::Value *,unsigned int,RBX::Reflection::Value,std::allocator<RBX::Reflection::Value> >(RBX::Reflection::Value *,unsigned int,RBX::Reflection::Value const &,std::allocator<RBX::Reflection::Value> &,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag);
