// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0055d6d0 class RBX::Reflection::Value * __cdecl std::_Uninit_copy<class RBX::Reflection::Value *,class RBX::Reflection::Value *,class std::allocator<class RBX::Reflection::Value> >(class RBX::Reflection::Value *,class RBX::Reflection::Value *,class RBX::Reflection::Value *,class std::allocator<class RBX::Reflection::Value> &,struct std::_Nonscalar_ptr_iterator_tag,struct std::_Range_checked_iterator_tag) as its own unit (template mode, extract_fn.py; includes from ValueVector.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/type.h"

template RBX::Reflection::Value * std::_Uninit_copy<RBX::Reflection::Value *,RBX::Reflection::Value *,std::allocator<RBX::Reflection::Value> >(RBX::Reflection::Value *,RBX::Reflection::Value *,RBX::Reflection::Value *,std::allocator<RBX::Reflection::Value> &,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag);
