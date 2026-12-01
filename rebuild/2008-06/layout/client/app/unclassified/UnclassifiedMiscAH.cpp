#include <functional>
#include <boost/shared_ptr.hpp>
#include <boost/function.hpp>
#include <boost/signal.hpp>

namespace RBX { class Instance; }

// INFERRED: this target is the vendor (boost.signals) template member
//   signal1<void, shared_ptr<Instance>, last_value<void>, int, std::less<int>,
//           function<void(shared_ptr<Instance>)> >::connect(const slot_type&, connect_position)
// as instantiated from v8datamodel/FlagStand.cpp. Its body is:
//
//   if (!in_slot.is_active()) return signals::connection();
//   return impl->connect_slot(in_slot.get_slot_function(), stored_group(),
//                             in_slot.get_data(), at);
//
// We reproduce it by explicitly instantiating that exact member, so the
// compiler emits the vendor implementation with its real mangled name.

typedef boost::signal1<
    void,
    boost::shared_ptr<RBX::Instance>,
    boost::last_value<void>,
    int,
    std::less<int>,
    boost::function<void (boost::shared_ptr<RBX::Instance>)>
> InstanceSignal1;

template boost::signals::connection
InstanceSignal1::connect(const InstanceSignal1::slot_type& in_slot,
                         boost::signals::connect_position at);

#include <stdlib.h>

// INFERRED: stand-in for RBX::Reflection::SignalDesc<RBX::RunService, void(float)>.
// Its constructor is a __thiscall member, so ecx = object and edx is never loaded.
struct SignalDescStub {
    // ??0?$SignalDesc@VRunService@RBX@@$$A6AXM@Z@Reflection@RBX@@QAE@PBD0@Z (0x0041bd20)
    void ctor(const char* name, const char* arg);
};

// INFERRED: global object at 0x96ce90
extern SignalDescStub g_0096ce90;

// INFERRED: compiler-generated atexit destructor stub for the global above
extern "C" void fn_007fa760();

extern "C" void fn_007eef20()
{
    g_0096ce90.ctor("DocumentComplete", "url");
    atexit(fn_007fa760);
}

// 0041a1d0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('manager', '', 'void')]
#include <string>
#include <vector>
#include <boost/bind.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "AppLeaves2008/DHTMLWindow2008.h"

typedef boost::_bi::bind_t<void,boost::_mfi::mf1<void,DHTMLWindow,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,boost::_bi::list2<boost::_bi::value<boost::shared_ptr<DHTMLWindow> >,boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > > F;
template struct boost::detail::function::functor_manager<F, std::allocator<boost::function_base> >;

#include <new>

extern "C" int __fastcall fn_0041a820(void* self, int unusedEdx, int a1);

// INFERRED: holder<boost::function<void(shared_ptr<Instance>)>> is 0x28 bytes:
// vtable at +0, 'held' (the boost::function) at +8. Its copy constructor is fn_0041a820,
// a real __thiscall constructor that returns 'this'. It is declared but not defined here,
// so the compiler emits a thiscall (no edx setup) and uses the returned this in eax.
struct HolderFn {
    char data[0x28];
    HolderFn(const void* value);
};

// Alias the member-constructor symbol to the fixed-convention fn_ name.
#pragma comment(linker, "/alternatename:??0HolderFn@@QAE@PBX@Z=@fn_0041a820@12")

// INFERRED: the allocator call at 0x6a0920 is operator new(size_t).
// virtual placeholder* clone() const { return new holder(held); }
extern "C" void* __fastcall fn_0041a890(void* self, int unusedEdx)
{
    return new HolderFn((const char*)self + 8);
}
