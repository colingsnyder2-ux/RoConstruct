// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 005c1650 public: __thiscall boost::detail::shared_count::shared_count<class RBX::GeometryService *,class RBX::Creatable<class RBX::Instance>::Deleter>(class RBX::GeometryService *,class RBX::Creatable<class RBX::Instance>::Deleter) as its own unit (template mode, extract_fn.py; includes from ServiceCreateGeometryService.cpp), no afx prelude.
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/GeometryService.h"
#include "util/Object.h"

template boost::detail::shared_count::shared_count<RBX::GeometryService *,RBX::Creatable<RBX::Instance>::Deleter>(RBX::GeometryService *,RBX::Creatable<RBX::Instance>::Deleter);
