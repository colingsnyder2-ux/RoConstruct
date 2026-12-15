// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/boost-function-pod-vtable
// 004b1cd0: SignalDescImpl<0, void()>::GenericSlotAdapter::operator() (real reflection/signal.h, real boost 1.34 any/vector);
// same body shape as the arity-2 adapter in AppUnit554RunServiceTemplates.cpp with an empty argument vector.
#include <string>
#include <vector>
#include <boost/any.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/function.hpp>
#include "reflection/signal.h"
namespace RBX { namespace Reflection {
template<class S>
void SignalDescImpl<0, S>::GenericSlotAdapter::operator()()
{
	GenericSlotWrapper& w = *wrapper; // wrapper deref hoisted before the args vector (original loads it first); a named reference is the only spelling found
	std::vector<boost::any> args;
	w.execute(args);
}
template class SignalDescImpl<0, void()>;
} }
template void RBX::Reflection::SignalDescImpl<0, void()>::GenericSlotAdapter::operator()();
