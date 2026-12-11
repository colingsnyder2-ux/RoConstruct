// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00620310 public: virtual void __thiscall RBX::Reflection::TGenericSlotWrapper<class FunctionScriptSlot>::execute(class std::vector<class boost::any,class std::allocator<class boost::any> > const &) as its own unit (template mode, extract_fn.py; includes from LuaSignalBridge.cpp), no afx prelude.
#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "G3D/format.h"
#include "util/standardout.h"
using namespace RBX;
using namespace RBX::Lua;
using namespace RBX::Reflection;

template void RBX::Reflection::TGenericSlotWrapper<FunctionScriptSlot>::execute(std::vector<boost::any,std::allocator<boost::any> > const &);
