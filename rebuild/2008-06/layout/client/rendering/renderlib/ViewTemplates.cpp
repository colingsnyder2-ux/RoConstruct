// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/ViewNew2008.h"
#include "v8tree/Instance.h"
#include <boost/any.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <memory>

typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::ViewNew::ViewRbxGfx, bool>,
    boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewRbxGfx*>, boost::arg<1> > >
    InvalidateLightingBind;
typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::ViewNew::ViewRbxGfx, boost::shared_ptr<RBX::Instance> >,
    boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewRbxGfx*>, boost::arg<1> > >
    DescendantAddedBind;

template std::auto_ptr<RBX::RenderBase::SceneManager>::~auto_ptr();
template std::auto_ptr<RBX::ViewNew::MaterialFactory>::~auto_ptr();
template struct boost::detail::function::functor_manager<InvalidateLightingBind, std::allocator<boost::function_base> >;
template struct boost::detail::function::functor_manager<DescendantAddedBind, std::allocator<boost::function_base> >;
template void RBX::Instance::visitDescendents<DescendantAddedBind>(DescendantAddedBind) const;
template class boost::any::holder<boost::function<void(bool)> >;
template boost::any::any(const boost::function<void(bool)>&);
