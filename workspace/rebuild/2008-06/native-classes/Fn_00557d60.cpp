// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00557d60 protected: void __thiscall RBX::Notifier<class RBX::Instance,struct RBX::AncestorChanged>::raise(struct RBX::AncestorChanged,class RBX::Listener<class RBX::Instance,struct RBX::AncestorChanged> *)const  as its own unit (template mode, extract_fn.py; includes from AppUnit558_2008Instance.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/Events.h"
#include "v8tree/Instance.h"

template void RBX::Notifier<RBX::Instance,RBX::AncestorChanged>::raise(RBX::AncestorChanged,RBX::Listener<RBX::Instance,RBX::AncestorChanged> *)const;
