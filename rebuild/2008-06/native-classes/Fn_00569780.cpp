// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00569780 protected: void __thiscall RBX::Notifier<class RBX::StandardOut,struct RBX::StandardOutMessage>::raise(struct RBX::StandardOutMessage,class RBX::Listener<class RBX::StandardOut,struct RBX::StandardOutMessage> *)const  as its own unit (template mode, extract_fn.py; includes from standardout.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/Events.h"
#include "util/standardout.h"

template void RBX::Notifier<RBX::StandardOut,RBX::StandardOutMessage>::raise(RBX::StandardOutMessage,RBX::Listener<RBX::StandardOut,RBX::StandardOutMessage> *)const;
