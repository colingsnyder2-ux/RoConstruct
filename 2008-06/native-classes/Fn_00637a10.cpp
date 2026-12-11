// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 00637a10 hand-written: boost::detail::function::void_function_obj_invoker1<SignalDescImpl<1,void(double)>::GenericSlotAdapter,void,double>::invoke (template mode).
#include <vector>
#include <string>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include <boost/function.hpp>
#include "reflection/signal.h"

template void boost::detail::function::void_function_obj_invoker1<RBX::Reflection::SignalDescImpl<1, void(double)>::GenericSlotAdapter, void, double>::invoke(boost::detail::function::function_buffer&, double);
