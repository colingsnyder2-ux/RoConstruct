// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0042d590 protected: void __thiscall std::vector<class RBX::Reflection::Value,class std::allocator<class RBX::Reflection::Value> >::_Destroy(class RBX::Reflection::Value *,class RBX::Reflection::Value *) as its own unit (template mode, extract_fn.py; includes from AppUnit424_2008ScriptContextTemplates.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/type.h"

template void std::vector<RBX::Reflection::Value,std::allocator<RBX::Reflection::Value> >::_Destroy(RBX::Reflection::Value *,RBX::Reflection::Value *);
