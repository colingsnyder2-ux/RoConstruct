// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0042d3d0 public: void __thiscall std::allocator<class RBX::Reflection::Value>::destroy(class RBX::Reflection::Value *) as its own unit (template mode, extract_fn.py; includes from AppUnit424_2008ScriptContextTemplates.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/type.h"

template void std::allocator<RBX::Reflection::Value>::destroy(RBX::Reflection::Value *);
