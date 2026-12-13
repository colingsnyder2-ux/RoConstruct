// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// 00554690 protected: void __thiscall RBX::Notifier<class RBX::RunService,class RBX::RunTransition>::raise(class RBX::RunTransition,class RBX::Listener<class RBX::RunService,class RBX::RunTransition> *)const  as its own unit (template mode, extract_fn.py; includes from AppUnit54C_2008RunService.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/Events.h"
#include "util/RunStateOwner.h"

template void RBX::Notifier<RBX::RunService,RBX::RunTransition>::raise(RBX::RunTransition,RBX::Listener<RBX::RunService,RBX::RunTransition> *)const;
