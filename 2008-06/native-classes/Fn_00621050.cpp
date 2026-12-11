// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00621050 protected: void __thiscall std::vector<struct RBX::Lua::YieldingThreads::WaitingThread,class std::allocator<struct RBX::Lua::YieldingThreads::WaitingThread> >::_Insert_n(class std::_Vector_const_iterator<struct RBX::Lua::YieldingThreads::WaitingThread,class std::allocator<struct RBX::Lua::YieldingThreads::WaitingThread> >,unsigned int,struct RBX::Lua::YieldingThreads::WaitingThread const &) as its own unit (template mode, extract_fn.py; includes from YieldingThreadsResume2008.cpp), no afx prelude.
#include "script/ScriptEvent.h"

template void std::vector<RBX::Lua::YieldingThreads::WaitingThread,std::allocator<RBX::Lua::YieldingThreads::WaitingThread> >::_Insert_n(std::_Vector_const_iterator<RBX::Lua::YieldingThreads::WaitingThread,std::allocator<RBX::Lua::YieldingThreads::WaitingThread> >,unsigned int,RBX::Lua::YieldingThreads::WaitingThread const &);
