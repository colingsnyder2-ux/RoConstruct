// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0042d630 public: __thiscall std::vector<class RBX::Reflection::Value,class std::allocator<class RBX::Reflection::Value> >::~vector<class RBX::Reflection::Value,class std::allocator<class RBX::Reflection::Value> >(void) as its own unit (template mode, extract_fn.py; includes from AppUnit424_2008ScriptContextTemplates.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/type.h"

template std::vector<RBX::Reflection::Value,std::allocator<RBX::Reflection::Value> >::~vector<RBX::Reflection::Value,std::allocator<RBX::Reflection::Value> >(void);
