#include <new>

extern "C" int __fastcall fn_0048dc30(void* self, int unusedEdx, int a1);

struct Local_0048dca0 {
    char pad[0x28];
    // INFERRED: holder copy-ctor, 0x28-byte object; 0x6a0920 is the global operator new
    __forceinline Local_0048dca0(const void* held) { fn_0048dc30(this, 0, (int)held); }
};

// boost::any::holder<boost::function<void(shared_ptr<Instance>)>>::clone
extern "C" Local_0048dca0* __fastcall fn_0048dca0(char* self, int unusedEdx)
{
    return new Local_0048dca0(self + 8);
}

#include <boost/shared_ptr.hpp>
#include <boost/signal.hpp>

namespace RBX { class Instance; }

// This target is the vendor boost::signal1<...>::connect(const slot_type&, connect_position).
// The vendor template body is:
//   if (!in_slot.is_active()) return signals::connection();
//   return impl->connect_slot(in_slot.get_slot_function(), stored_group(),
//                             in_slot.get_data(), at);
// The template arguments below are the defaults spelled out in the mangled name:
// last_value<void>, int, std::less<int>, function<void(shared_ptr<Instance>)>.
// INFERRED: emitting it through an explicit instantiation of the boost template
// reproduces the vendor statements and inlining.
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

#include <functional>
#include <boost/function.hpp>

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

//
// Vendor code: boost::signal1<void, shared_ptr<RBX::Instance>, ...>::connect
// (instantiated in rbxgs v8datamodel/FlagStand.cpp).
//
// The body is boost's own template implementation:
//
//   if (!in_slot.is_active())
//     return signals::connection();
//   return impl->connect_slot(in_slot.get_slot_function(), any(),
//                             in_slot.get_data(), at);
//
// The function is emitted by explicitly instantiating that member
// rather than re-implementing it by hand.

// INFERRED: the template arguments are recovered from the mangled name
// ?connect@?$signal1@XV?$shared_ptr@VInstance@RBX@@@boost@@U?$last_value@X@2@HU?$less@H@std@@V?$function@$$A6AXV?$shared_ptr@VInstance@RBX@@@boost@@@ZV?$allocator@X@std@@@2@@boost@@
// i.e. R = void, T1 = shared_ptr<Instance>, Combiner = last_value<void>,
//      Group = int, GroupCompare = std::less<int>,
//      SlotFunction = boost::function<void(shared_ptr<Instance>)>.
template boost::signals::connection
boost::signal1<
    void,
    boost::shared_ptr<RBX::Instance>,
    boost::last_value<void>,
    int,
    std::less<int>,
    boost::function<void(boost::shared_ptr<RBX::Instance>)>
>::connect(const slot_type& in_slot, boost::signals::connect_position at);
