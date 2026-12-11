// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/boost-function-pod-vtable
// W5: 005a11c0 boost::function manager for bind_t<double, double(*)(CodeProfiler*), list1<value<CodeProfiler*>>> (Workspace "FPS" stats item).
#include <boost/function.hpp>
#include <boost/bind.hpp>
#include "util/Profiling.h"
template struct boost::detail::function::functor_manager<boost::_bi::bind_t<double, double (*)(RBX::Profiling::CodeProfiler*), boost::_bi::list1<boost::_bi::value<RBX::Profiling::CodeProfiler*> > >, std::allocator<boost::function_base> >;
