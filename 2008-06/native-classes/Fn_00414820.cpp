// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00414820 public: __thiscall boost::detail::shared_count::shared_count<class RBX::ModelInstance *,class RBX::Creatable<class RBX::Instance>::Deleter>(class RBX::ModelInstance *,class RBX::Creatable<class RBX::Instance>::Deleter) as its own unit (template mode, extract_fn.py; includes from AppUnit40C_2008Creators.cpp), no afx prelude.
#include "ChatEnter.h"
#include "Network/Players.h"
#include "v8datamodel/ModelInstance.h"
#include "script/Script.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "util/Object.h"

template boost::detail::shared_count::shared_count<RBX::ModelInstance *,RBX::Creatable<RBX::Instance>::Deleter>(RBX::ModelInstance *,RBX::Creatable<RBX::Instance>::Deleter);
