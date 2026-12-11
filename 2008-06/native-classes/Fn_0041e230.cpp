// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0041e230 public: __thiscall boost::detail::shared_count::shared_count<class RBX::ContentProvider *,class RBX::Creatable<class RBX::Instance>::Deleter>(class RBX::ContentProvider *,class RBX::Creatable<class RBX::Instance>::Deleter) as its own unit (template mode, extract_fn.py; includes from ContentProviderServiceCreate.cpp), no afx prelude.
#include "util/NativeContentProvider.h"
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"

template boost::detail::shared_count::shared_count<RBX::ContentProvider *,RBX::Creatable<RBX::Instance>::Deleter>(RBX::ContentProvider *,RBX::Creatable<RBX::Instance>::Deleter);
