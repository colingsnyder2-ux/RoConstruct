// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0040b1e0 public: __thiscall boost::detail::shared_count::shared_count<class RBX::Metadata::Reflection *,class RBX::Creatable<class RBX::Instance>::Deleter>(class RBX::Metadata::Reflection *,class RBX::Creatable<class RBX::Instance>::Deleter) as its own unit (template mode, extract_fn.py; includes from MetadataReflectionSingleton.cpp), no afx prelude.
#include <afxwin.h>
#include <afxpriv.h>
#include <shlwapi.h>
#include "reflection/Metadata.h"

template boost::detail::shared_count::shared_count<RBX::Metadata::Reflection *,RBX::Creatable<RBX::Instance>::Deleter>(RBX::Metadata::Reflection *,RBX::Creatable<RBX::Instance>::Deleter);
