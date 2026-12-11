// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00409270 public: __thiscall boost::detail::shared_count::shared_count<class RBX::Network::Player *,class RBX::Creatable<class RBX::Instance>::Deleter>(class RBX::Network::Player *,class RBX::Creatable<class RBX::Instance>::Deleter) as its own unit (template mode, extract_fn.py; includes from AppUnit400_2008Creators.cpp), no afx prelude.
#include "util/RunStateOwner.h"
#include "v8datamodel/DebugSettings.h"
#include "CRenderSettings.h"
#include "v8datamodel/Team.h"
#include "Network/Player.h"
#include "v8datamodel/Selection.h"
#include "util/Object.h"

template boost::detail::shared_count::shared_count<RBX::Network::Player *,RBX::Creatable<RBX::Instance>::Deleter>(RBX::Network::Player *,RBX::Creatable<RBX::Instance>::Deleter);
