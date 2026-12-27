// Vector3.cpp
// G3D Vector3 code; here it mainly instantiates a templated signal slot constructor.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Explicit instantiations the client link takes from this unit.
#include <deque>
#include <set>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/shared_ptr.hpp>
#include "G3D/TextInput.h"
#include "ActiveDocView.h"
#include "ViewNew/PartChunk.h"
#include "v8tree/Instance.h"

// 004e9e80: boost machinery instantiated for the functor whose typeid the binary names here

typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::ViewNew::PartChunk, boost::shared_ptr<RBX::Instance> >,
    boost::_bi::list2<boost::_bi::value<RBX::ViewNew::PartChunk*>, boost::arg<1> > >
    F;

template class std::_Tree<
    std::_Tset_traits<ActiveDocView*, std::less<ActiveDocView*>, std::allocator<ActiveDocView*>, 0> >;
template class std::deque<G3D::Token, std::allocator<G3D::Token> >;
template boost::slot<boost::function<void(boost::shared_ptr<RBX::Instance>), std::allocator<void> > >::slot(const F&);
