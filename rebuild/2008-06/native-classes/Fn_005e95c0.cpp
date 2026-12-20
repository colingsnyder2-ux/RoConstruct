// native-flags: /I{headers}/variants/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /I{headers}/engine-world
// 005e95c0 protected: void __thiscall RBX::Notifier<class RBX::World,struct RBX::AutoJoin>::raise(struct RBX::AutoJoin,class RBX::Listener<class RBX::World,struct RBX::AutoJoin> *)const  as its own unit (template mode, extract_fn.py; includes from RBXWorldRecovery_005e9170.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/Events.h"
#include "v8world/World.h"

template void RBX::Notifier<RBX::World,RBX::AutoJoin>::raise(RBX::AutoJoin,RBX::Listener<RBX::World,RBX::AutoJoin> *)const;
