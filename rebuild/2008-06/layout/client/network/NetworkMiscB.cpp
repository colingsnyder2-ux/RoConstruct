// 0048e5d0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<boost::function_base> (boost default) over the byte-identical [('ctor', 'functionN', 'void')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "Network/Player.h"

typedef boost::_bi::bind_t<void,boost::_mfi::mf0<void,RBX::Network::Player>,boost::_bi::list1<boost::_bi::value<boost::shared_ptr<RBX::Network::Player> > > > F;
template boost::function0<void, std::allocator<boost::function_base> >::function0(F, boost::enable_if_c<(boost::type_traits::ice_not<(boost::is_integral<F>::value)>::value), int>::type);

// 00492a90: real name from the identity registry; body byte-proved against the native headers (named lane)

namespace boost {

template<class Target, class Source>
Target polymorphic_cast(Source* x);

template<>
RBX::Network::Player* polymorphic_cast<RBX::Network::Player*, RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase* x)
{
	RBX::Network::Player* tmp = dynamic_cast<RBX::Network::Player*>(x);
	if (tmp == 0)
		throw std::bad_cast("bad cast");
	return tmp;
}

}

// 00496eb0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "Network/Players.h"

template std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Nodeptr
std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Buynode();

// 00496f50: real name from the identity registry; body byte-proved against the native headers (named lane)

template void std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Incsize(std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::size_type);

// 00496c20: translated from its byte-exact mined analog against the 2007 rbxgs donor headers (donor_translate.py); byte-proved standalone

typedef boost::shared_ptr<void> Shared;

namespace RBX {
    void __cdecl makeGuidString(std::string& s);
}

struct S {
    std::string first;
    std::string second;
    Shared owner;
    Shared empty;
    S(const char* text, Shared value);
};

S::S(const char* text, Shared value)
    : first(), second(text), owner(value), empty()
{
    RBX::makeGuidString(first);
}
