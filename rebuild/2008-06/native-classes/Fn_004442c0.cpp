// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// 004442c0 protected: void __thiscall std::vector<struct RBX::MergeBinder::IDREFItem,class std::allocator<struct RBX::MergeBinder::IDREFItem> >::_Insert_n(class std::_Vector_const_iterator<struct RBX::MergeBinder::IDREFItem,class std::allocator<struct RBX::MergeBinder::IDREFItem> >,unsigned int,struct RBX::MergeBinder::IDREFItem const &) as its own unit (template mode, extract_fn.py; includes from ArchiveBinder.cpp), no afx prelude.
#include "metadata-load/v8xml/SerializerV2.h"

template void std::vector<RBX::MergeBinder::IDREFItem,std::allocator<RBX::MergeBinder::IDREFItem> >::_Insert_n(std::_Vector_const_iterator<RBX::MergeBinder::IDREFItem,std::allocator<RBX::MergeBinder::IDREFItem> >,unsigned int,RBX::MergeBinder::IDREFItem const &);
