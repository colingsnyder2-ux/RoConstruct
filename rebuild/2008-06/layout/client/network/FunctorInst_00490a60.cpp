// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "v8tree/Instance.h"
typedef boost::_bi::bind_t<void,
    void (*)(boost::shared_ptr<RBX::Instance>, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,
                                                   std::allocator<boost::shared_ptr<RBX::Instance> > > >),
    boost::_bi::list2<boost::_bi::value<boost::shared_ptr<RBX::Instance> >,
        boost::_bi::value<boost::shared_ptr<
            std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > > > > >
    F;
