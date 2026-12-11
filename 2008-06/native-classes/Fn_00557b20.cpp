// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00557b20 protected: void __thiscall RBX::Notifier<class RBX::Instance,struct RBX::ChildRemoved>::raise(struct RBX::ChildRemoved,class RBX::Listener<class RBX::Instance,struct RBX::ChildRemoved> *)const  as its own unit (template mode, extract_fn.py; includes from InstancePredelete.cpp), no afx prelude.
#include "v8tree/Instance.h"
#include "v8tree/PropertyChanged.h"
#include "v8tree/InstanceEvents.h"
#include <algorithm>

template void RBX::Notifier<RBX::Instance,RBX::ChildRemoved>::raise(RBX::ChildRemoved,RBX::Listener<RBX::Instance,RBX::ChildRemoved> *)const;
