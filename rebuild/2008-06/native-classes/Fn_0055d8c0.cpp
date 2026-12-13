// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0055d8c0 protected: struct std::_List_nod<struct RBX::ContentProvider::FailedUrl,class std::allocator<struct RBX::ContentProvider::FailedUrl> >::_Node * __thiscall std::list<struct RBX::ContentProvider::FailedUrl,class std::allocator<struct RBX::ContentProvider::FailedUrl> >::_Buynode(struct std::_List_nod<struct RBX::ContentProvider::FailedUrl,class std::allocator<struct RBX::ContentProvider::FailedUrl> >::_Node *,struct std::_List_nod<struct RBX::ContentProvider::FailedUrl,class std::allocator<struct RBX::ContentProvider::FailedUrl> >::_Node *,struct RBX::ContentProvider::FailedUrl const &) as its own unit (template mode, extract_fn.py; includes from ContentProvider.cpp), no afx prelude.
#include "util/NativeContentProvider.h"
#include "util/Http.h"
#include "util/standardout.h"
#include <algorithm>

template std::_List_nod<RBX::ContentProvider::FailedUrl,std::allocator<RBX::ContentProvider::FailedUrl> >::_Node * std::list<RBX::ContentProvider::FailedUrl,std::allocator<RBX::ContentProvider::FailedUrl> >::_Buynode(std::_List_nod<RBX::ContentProvider::FailedUrl,std::allocator<RBX::ContentProvider::FailedUrl> >::_Node *,std::_List_nod<RBX::ContentProvider::FailedUrl,std::allocator<RBX::ContentProvider::FailedUrl> >::_Node *,RBX::ContentProvider::FailedUrl const &);
