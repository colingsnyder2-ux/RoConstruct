// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /I{headers}/part-embedded
// 004094e0 public: __thiscall boost::detail::shared_count::shared_count<class RBX::Selection *,class RBX::Creatable<class RBX::Instance>::Deleter>(class RBX::Selection *,class RBX::Creatable<class RBX::Instance>::Deleter) as its own unit (template mode, extract_fn.py; includes from HumanoidCamera.cpp), no afx prelude.
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "util/NativeContentProvider.h"
#include "v8datamodel/PartInstance.h"
#include "v8kernel/KernelIndex.h"
#define NATIVE_HUMANOID_UNIT_CONNECTOR
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Tool.h"
#include "v8world/Joints2008.h"
#include "util/Math.h"
#include "Network/Players.h"        // findLocalCharacter 0049aca0 (render3dAdorn 005d9c30)
#include "v8datamodel/Workspace.h"  // native (read only): findWorkspace 005a3380 (render3dAdorn 005d9c30)
#include "v8datamodel/Selection.h"  // FilteredSelection<PartInstance> (getIgnorePrims 005db9e0)
#include <boost/thread/once.hpp>
#include <boost/bind.hpp>
#include <vector>

template boost::detail::shared_count::shared_count<RBX::Selection *,RBX::Creatable<RBX::Instance>::Deleter>(RBX::Selection *,RBX::Creatable<RBX::Instance>::Deleter);
