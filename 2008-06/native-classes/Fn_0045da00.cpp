// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0045da00 public: __thiscall boost::detail::shared_count::shared_count<class RBX::Camera *,class RBX::Creatable<class RBX::Instance>::Deleter>(class RBX::Camera *,class RBX::Creatable<class RBX::Instance>::Deleter) as its own unit (template mode, extract_fn.py; includes from AppUnit454_2008WndServices.cpp), no afx prelude.
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/Camera.h"
#include "util/Object.h"
#include "v8datamodel/PartInstance.h"     // setRenderImportance 0059dd50 (defined in PartInstanceProperties.cpp)
#include "v8datamodel/ModelInstance.h"

template boost::detail::shared_count::shared_count<RBX::Camera *,RBX::Creatable<RBX::Instance>::Deleter>(RBX::Camera *,RBX::Creatable<RBX::Instance>::Deleter);
