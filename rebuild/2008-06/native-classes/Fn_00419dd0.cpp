// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00419dd0 public: static void __cdecl boost::detail::function::void_function_obj_invoker0<class boost::_bi::bind_t<void,void (__cdecl*)(class boost::shared_ptr<struct RBX::worker_thread::data>,class boost::function0<enum RBX::worker_thread::work_result,class std::allocator<class boost::function_base> > const &),class boost::_bi::list2<class boost::_bi::value<class boost::shared_ptr<struct RBX::worker_thread::data> >,class boost::_bi::value<class boost::function0<enum RBX::worker_thread::work_result,class std::allocator<class boost::function_base> > > > >,void>::invoke(union boost::detail::function::function_buffer &) as its own unit (template mode, extract_fn.py; includes from ReflectionDescriptors.cpp), no afx prelude.
#include <vector>
// PARKED: bind_t::operator() (00419870) inlined into invoke here but out-of-line (list2 call 00418410) in the original; best 27.69
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "Network/Players.h"

template void boost::detail::function::void_function_obj_invoker0<boost::_bi::bind_t<void,void ( *)(boost::shared_ptr<RBX::worker_thread::data>,boost::function0<RBX::worker_thread::work_result,std::allocator<boost::function_base> > const &),boost::_bi::list2<boost::_bi::value<boost::shared_ptr<RBX::worker_thread::data> >,boost::_bi::value<boost::function0<RBX::worker_thread::work_result,std::allocator<boost::function_base> > > > >,void>::invoke(boost::detail::function::function_buffer &);
