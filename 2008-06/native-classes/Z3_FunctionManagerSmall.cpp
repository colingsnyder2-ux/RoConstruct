// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// Z3 STOPGAP: boost::function small-functor manager body 005a0a90 (clone = 16-byte copy, destroy = nop, else type_info compare), called
// by the 005a12a0 manager. INFERRED: the real functor type is unknown (typeid 0094b8c8); a local 16-byte trivially-copyable stand-in gives the same code.
#include <boost/function.hpp>
#include <boost/bind.hpp>
struct Z3F16_005a0a90 { void* a; int b, c, d; double operator()() const { return 0; } };
template struct boost::detail::function::functor_manager<Z3F16_005a0a90, std::allocator<boost::function_base> >;
