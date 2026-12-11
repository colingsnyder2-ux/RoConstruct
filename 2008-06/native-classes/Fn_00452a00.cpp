// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00452a00 public: class RBX::ChangeHistoryService * __thiscall RBX::ServiceProvider::find<class RBX::ChangeHistoryService>(void)const  as its own unit (template mode, extract_fn.py; includes from Q2ServicesCreateJoints.cpp), no afx prelude.
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "util/RunStateOwner.h"
#include "util/Sound.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/GameSettings.h"
#include "util/Object.h"
#include "v8datamodel/JointsService.h"

template RBX::ChangeHistoryService * RBX::ServiceProvider::find<RBX::ChangeHistoryService>(void)const;
