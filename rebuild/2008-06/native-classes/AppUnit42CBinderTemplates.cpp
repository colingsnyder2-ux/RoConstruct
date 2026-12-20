// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string /I{headers}/variants/boost-function-pod-vtable
#include <memory>
#include <boost/function.hpp>

namespace {
typedef bool (*PlainBoolCall)();
typedef boost::function0<bool, std::allocator<boost::function_base> > BoolFunction;
}

template BoolFunction& BoolFunction::operator=<PlainBoolCall>(PlainBoolCall);
