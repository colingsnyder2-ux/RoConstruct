// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/ChangeHistoryService.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>

typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::ChangeHistoryService, boost::shared_ptr<RBX::Instance> >,
    boost::_bi::list2<boost::_bi::value<RBX::ChangeHistoryService*>, boost::arg<1> > >
    ChangeHistoryInstanceBinder;
typedef boost::_bi::bind_t<void,
    boost::_mfi::mf2<void, RBX::ChangeHistoryService, boost::shared_ptr<RBX::Instance>,
        const RBX::Reflection::PropertyDescriptor*>,
    boost::_bi::list3<boost::_bi::value<RBX::ChangeHistoryService*>, boost::arg<1>, boost::arg<2> > >
    ChangeHistoryChangedBinder;

template boost::slot<boost::function<void(boost::shared_ptr<RBX::Instance>,
    const RBX::Reflection::PropertyDescriptor*)> >::slot(const ChangeHistoryChangedBinder&);

template boost::slot<boost::function<void(boost::shared_ptr<RBX::Instance>)> >::slot(
    const ChangeHistoryInstanceBinder&);
