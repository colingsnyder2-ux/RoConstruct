// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0048ee50 public: virtual void __thiscall boost::detail::sp_counted_impl_pd<class RBX::ArrowButton *,class RBX::Creatable<class RBX::Instance>::Deleter>::dispose(void) as its own unit (template mode, extract_fn.py; includes from Fn_0048ee50.cpp), no afx prelude. // PARKED: 40.91; dispose inlines Deleter::operator()=Instance::predelete (private static, no friend)+virtual delete; needs friend+inline body in leased core headers
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "gui/ArrowPanel.h"
#include "util/Object.h"
#include "v8tree/Instance.h"

template void boost::detail::sp_counted_impl_pd<RBX::ArrowButton *,RBX::Creatable<RBX::Instance>::Deleter>::dispose(void);
