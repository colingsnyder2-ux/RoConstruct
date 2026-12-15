// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00408d90 public: __thiscall boost::detail::shared_count::shared_count<class CRenderSettings *,class RBX::Creatable<class RBX::Instance>::Deleter>(class CRenderSettings *,class RBX::Creatable<class RBX::Instance>::Deleter) as its own unit (template mode, extract_fn.py; includes from AppUnit400_2008Creators.cpp), no afx prelude.
#include "util/RunStateOwner.h"
#include "v8datamodel/DebugSettings.h"
#include "CRenderSettings.h"
#include "v8datamodel/Team.h"
#include "Network/Player.h"
#include "v8datamodel/Selection.h"
#include "util/Object.h"

template boost::detail::shared_count::shared_count<CRenderSettings *,RBX::Creatable<RBX::Instance>::Deleter>(CRenderSettings *,RBX::Creatable<RBX::Instance>::Deleter);
