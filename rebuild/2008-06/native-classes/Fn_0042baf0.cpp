// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/boost-function-pod-vtable
// 0042baf0 public: __thiscall boost::thread_specific_ptr<class RBX::Security::Context>::thread_specific_ptr<class RBX::Security::Context>(void) as its own unit (template mode, extract_fn.py; includes from FunctorInst_0042baf0.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "security/SecurityContext.h"

template boost::thread_specific_ptr<RBX::Security::Context>::thread_specific_ptr<RBX::Security::Context>(void);
