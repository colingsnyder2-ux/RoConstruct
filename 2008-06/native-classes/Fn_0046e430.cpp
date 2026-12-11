// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0046e430 protected: void __thiscall std::vector<struct RBX::LDraw2Lua::NativeRobloxPart,class std::allocator<struct RBX::LDraw2Lua::NativeRobloxPart> >::_Insert_n(class std::_Vector_const_iterator<struct RBX::LDraw2Lua::NativeRobloxPart,class std::allocator<struct RBX::LDraw2Lua::NativeRobloxPart> >,unsigned int,struct RBX::LDraw2Lua::NativeRobloxPart const &) as its own unit (template mode, extract_fn.py; includes from LDrawMapOperations.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/LDrawMapRoot.h"

template void std::vector<RBX::LDraw2Lua::NativeRobloxPart,std::allocator<RBX::LDraw2Lua::NativeRobloxPart> >::_Insert_n(std::_Vector_const_iterator<RBX::LDraw2Lua::NativeRobloxPart,std::allocator<RBX::LDraw2Lua::NativeRobloxPart> >,unsigned int,RBX::LDraw2Lua::NativeRobloxPart const &);
