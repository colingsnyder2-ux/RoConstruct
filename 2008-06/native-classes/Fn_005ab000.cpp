// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 005ab000 public: virtual __thiscall RBX::Association<class RBX::Instance>::Item::~Item(void) as its own unit (template mode, extract_fn.py; includes from BoundFuncDescRecovery_00559cb0.cpp), no afx prelude.
// PARKED: Association<Instance>::Item header declares no members (original ~Item releases a shared_ptr at +8); needs header edit (util/Association.h); not built
#include "Network/Peer2008.h"
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "v8datamodel/DataModel.h"
#include "v8tree/Service.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Selection.h"
#include "util/ContentProvider.h"
#include <boost/shared_ptr.hpp>
#include <string>

template RBX::Association<RBX::Instance>::Item::~Item(void);
