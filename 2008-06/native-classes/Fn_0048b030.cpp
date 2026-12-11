// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /D_XTP_STATICLINK /D_XTPLIB_NOAUTOLINK /fp:fast /I{headers}-parent
// 0048b030 protected: void __thiscall RBX::Notifier<class RBX::Network::Player,struct RBX::Network::CharacterRemoving>::raise(struct RBX::Network::CharacterRemoving,class RBX::Listener<class RBX::Network::Player,struct RBX::Network::CharacterRemoving> *)const  as its own unit (template mode, extract_fn.py; includes from NetworkPlayer.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "Network/Player.h"
#include "util/Events.h"

template void RBX::Notifier<RBX::Network::Player,RBX::Network::CharacterRemoving>::raise(RBX::Network::CharacterRemoving,RBX::Listener<RBX::Network::Player,RBX::Network::CharacterRemoving> *)const;
