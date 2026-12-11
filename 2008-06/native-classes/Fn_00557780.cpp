// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00557780 protected: void __thiscall RBX::Notifier<class RBX::Instance,struct RBX::DescendantAdded>::raise(struct RBX::DescendantAdded,class RBX::Listener<class RBX::Instance,struct RBX::DescendantAdded> *)const  as its own unit (template mode, extract_fn.py; includes from AppUnit558_2008Instance.cpp), no afx prelude.
#include "AppUnit558_2008/InstanceDescendantRemoving2008.h"
#include "v8xml/XmlElement.h"
#include <algorithm>
#include "v8datamodel/MergeBinder2008.h"  // IReferenceBinder (announceID slot 0)
#include <boost/bind.hpp>

template void RBX::Notifier<RBX::Instance,RBX::DescendantAdded>::raise(RBX::DescendantAdded,RBX::Listener<RBX::Instance,RBX::DescendantAdded> *)const;
