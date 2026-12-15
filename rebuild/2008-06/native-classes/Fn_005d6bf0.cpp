// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 005d6bf0 protected: struct std::_List_nod<class RBX::TimerService::Item,class std::allocator<class RBX::TimerService::Item> >::_Node * __thiscall std::list<class RBX::TimerService::Item,class std::allocator<class RBX::TimerService::Item> >::_Buynode(struct std::_List_nod<class RBX::TimerService::Item,class std::allocator<class RBX::TimerService::Item> >::_Node *,struct std::_List_nod<class RBX::TimerService::Item,class std::allocator<class RBX::TimerService::Item> >::_Node *,class RBX::TimerService::Item const &) as its own unit (template mode, extract_fn.py; includes from TimerService.cpp), no afx prelude.
#include "v8datamodel/TimerService.h"
#include "util/standardout.h"
#include <G3D/System.h>
#include "humanoid/Humanoid2008.h"
#include "util/Object.h"
#include "util/Name.h"

template std::_List_nod<RBX::TimerService::Item,std::allocator<RBX::TimerService::Item> >::_Node * std::list<RBX::TimerService::Item,std::allocator<RBX::TimerService::Item> >::_Buynode(std::_List_nod<RBX::TimerService::Item,std::allocator<RBX::TimerService::Item> >::_Node *,std::_List_nod<RBX::TimerService::Item,std::allocator<RBX::TimerService::Item> >::_Node *,RBX::TimerService::Item const &);
