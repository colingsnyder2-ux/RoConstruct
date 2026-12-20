// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/dxinput /I{headers}/variants/uievent-native
// 00576450 protected: void __thiscall RBX::Notifier<class RBX::Workspace,class RBX::DrawChanged>::raise(class RBX::DrawChanged,class RBX::Listener<class RBX::Workspace,class RBX::DrawChanged> *)const  as its own unit (template mode, extract_fn.py; includes from DataModelFunc00577460.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/Events.h"
#include "v8datamodel/Workspace.h"

template void RBX::Notifier<RBX::Workspace,RBX::DrawChanged>::raise(RBX::DrawChanged,RBX::Listener<RBX::Workspace,RBX::DrawChanged> *)const;
