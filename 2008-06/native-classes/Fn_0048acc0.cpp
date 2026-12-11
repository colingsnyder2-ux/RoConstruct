// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0048acc0 public: __thiscall boost::detail::shared_count::shared_count<class RBX::TimerService *,class RBX::Creatable<class RBX::Instance>::Deleter>(class RBX::TimerService *,class RBX::Creatable<class RBX::Instance>::Deleter) as its own unit (template mode, extract_fn.py; includes from AppUnit48C_2008Services.cpp), no afx prelude.
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/Backpack.h"
#include "util/RunStateOwner.h"
#include "Network/Player.h"
#include "Network/Players.h"

template boost::detail::shared_count::shared_count<RBX::TimerService *,RBX::Creatable<RBX::Instance>::Deleter>(RBX::TimerService *,RBX::Creatable<RBX::Instance>::Deleter);
