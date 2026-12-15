// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/_scratch_service
// 005727d0 protected: void __thiscall RBX::Notifier<class RBX::ServiceProvider,struct RBX::ServiceRemoving>::raise(struct RBX::ServiceRemoving,class RBX::Listener<class RBX::ServiceProvider,struct RBX::ServiceRemoving> *)const  as its own unit (template mode, extract_fn.py; includes from ServiceProviderChildHandlers.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/Events.h"
#include "v8tree/Service.h"

template void RBX::Notifier<RBX::ServiceProvider,RBX::ServiceRemoving>::raise(RBX::ServiceRemoving,RBX::Listener<RBX::ServiceProvider,RBX::ServiceRemoving> *)const;
