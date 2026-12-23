// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: std::allocator<void> (boost default) over the byte-identical [('ctor', 'function', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "util/NativeContentProvider.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/ModelInstance.h"
#include "Network/Player.h"
#include "Network/Players.h"

typedef boost::_bi::bind_t<void,void (*)(boost::shared_ptr<RBX::Instance>,boost::shared_ptr<RBX::RunService>,RBX::ContentProvider::RequestResult,boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > >),boost::_bi::list4<boost::_bi::value<boost::shared_ptr<RBX::ModelInstance> >,boost::_bi::value<boost::shared_ptr<RBX::RunService> >,boost::arg<1>,boost::arg<2> > > F;
template boost::slot<boost::function<void (RBX::ContentProvider::RequestResult, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > >), std::allocator<void> > >::slot(const F&);      // emits the function constructor at 00493210 as its callee

namespace boost
{
	template<class Target, class Source>
	Target polymorphic_cast(Source* x);

}

class XmlElement;

typedef boost::_bi::bind_t<void, void (__cdecl*)(const RBX::Network::AbuseReport::Message&, XmlElement*),
	boost::_bi::list2<boost::arg<1>, boost::_bi::value<XmlElement*> > > AbuseVisitFn;

typedef std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> > AbuseMsgList;

template AbuseVisitFn std::for_each<AbuseMsgList::_Iterator<1>, AbuseVisitFn>(
	AbuseMsgList::_Iterator<1> first,
	AbuseMsgList::_Iterator<1> last,
	AbuseVisitFn f);

typedef boost::shared_ptr<void> Shared;

namespace RBX
{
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

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void std::list<RBX::Network::AbuseReport::Message,
    std::allocator<RBX::Network::AbuseReport::Message> >::_Incsize(std::list<RBX::Network::AbuseReport::Message,
    std::allocator<RBX::Network::AbuseReport::Message> >::size_type);
