// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: std::allocator<void> (signal path: caller 0041cff0) over the byte-identical [('ctor', 'functionN', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"
typedef RBX::Reflection::SignalDescImpl<1,
    void(std::basic_string<char, std::char_traits<char>, std::allocator<char> >)>::GenericSlotAdapter F;
template boost::function1<void, std::basic_string<char, std::char_traits<char>, std::allocator<char> >,
    std::allocator<void> >::function1(F,
    boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);
