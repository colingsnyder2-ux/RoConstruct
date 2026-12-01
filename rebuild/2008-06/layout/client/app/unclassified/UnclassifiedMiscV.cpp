// INFERRED: the object layout is minimal. It has a vptr at +0 and an owned pointer at +0x1c (0x97d7a0 - 0x97d784).
// INFERRED: 0x80b730 is the base-class vtable that the inlined ~BoundProp/~PropDescriptor chain stores.
// INFERRED: a dynamic atexit destructor can't be written under its mangled name here, so it uses the fn_ convention.
struct PropObj {
    void** vtbl;
    char pad[0x18];
    void* owned;
};

extern PropObj g_prop_SkyRt;        // 0x97d784 (Sky::prop_SkyRt)
extern void* g_vtbl_0080b730[];

extern "C" void fn_008010c0()
{
    if (g_prop_SkyRt.owned)
        operator delete(g_prop_SkyRt.owned);
    g_prop_SkyRt.vtbl = g_vtbl_0080b730;
}

// 00596bd0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>

typedef boost::detail::tss_adapter<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > F;
template boost::thread_specific_ptr<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >::thread_specific_ptr();

// 00596b30: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
typedef boost::detail::tss_adapter<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > F;
template boost::function1<void, void *, std::allocator<boost::function_base> >::function1(F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);
