// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 004ca3c0 public: __thiscall boost::detail::shared_count::shared_count<class RBX::PhysicsService *,class RBX::Creatable<class RBX::Instance>::Deleter>(class RBX::PhysicsService *,class RBX::Creatable<class RBX::Instance>::Deleter) as its own unit (template mode, extract_fn.py; includes from NativeServicesLayout.cpp), no afx prelude.
#include <stddef.h>
#include "v8datamodel/JointsService.h"
#include "v8datamodel/PhysicsService.h"
#include "Network/NetworkSettings.h"

template boost::detail::shared_count::shared_count<RBX::PhysicsService *,RBX::Creatable<RBX::Instance>::Deleter>(RBX::PhysicsService *,RBX::Creatable<RBX::Instance>::Deleter);
