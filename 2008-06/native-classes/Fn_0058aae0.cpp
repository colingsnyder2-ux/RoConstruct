// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /GS-
// hand-written 0058aae0 boost::slot<function<void(shared_ptr<Instance>,PropertyDescriptor const*)>> ctor from bind(mf2, ChangeHistoryService*, _1, _2)
// PARKED: bind_t 16B copy regs differ (ours loads 4 regs then stores, orig interleaves ebx; ours pushes edi/ebp extra); best 67.25
#include "v8datamodel/ChangeHistoryService.h"
#include "v8tree/Instance.h"
#include <boost/bind.hpp>

typedef boost::slot<boost::function<void (boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *),std::allocator<void> > > SlotT;
typedef boost::_bi::bind_t<void,boost::_mfi::mf2<void,RBX::ChangeHistoryService,boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *>,boost::_bi::list3<boost::_bi::value<RBX::ChangeHistoryService *>,boost::arg<1>,boost::arg<2> > > BindT;
template SlotT::slot(BindT const &);
