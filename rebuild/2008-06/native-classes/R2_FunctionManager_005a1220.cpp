// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// R2 STOPGAP: boost::function small-functor manager 005a1220 (manage) -> 005a09d0 (manager body), typeid 0094b7c8. Same shape as Z3_FunctionManagerSmall.cpp.
// INFERRED: the real functor type is unknown; a local 16-byte trivially-copyable stand-in gives the same code.
#include <boost/function.hpp>
#include <boost/bind.hpp>
struct R2F16_005a1220 { void* a; int b, c, d; double operator()() const { return 0; } };
template struct boost::detail::function::functor_manager<R2F16_005a1220, std::allocator<boost::function_base> >;
