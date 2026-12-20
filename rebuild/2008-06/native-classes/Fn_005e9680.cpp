// native-flags: /I{headers}/variants/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /I{headers}/engine-world
// 005e9680 protected: void __thiscall RBX::Notifier<class RBX::World,struct RBX::AutoDestroy>::raise(struct RBX::AutoDestroy,class RBX::Listener<class RBX::World,struct RBX::AutoDestroy> *)const  as its own unit (template mode, extract_fn.py; includes from RBXWorldRecovery_005e9170.cpp), no afx prelude.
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

template void RBX::Notifier<RBX::World,RBX::AutoDestroy>::raise(RBX::AutoDestroy,RBX::Listener<RBX::World,RBX::AutoDestroy> *)const;
