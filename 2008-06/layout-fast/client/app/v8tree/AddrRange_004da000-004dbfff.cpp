// 00559f50: explicit instantiation of the class the body at 00559f50 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8tree/Instance.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Instance,class boost::shared_ptr<class RBX::Instance> __cdecl(void),0>;

// 0055a0c0: explicit instantiation of the class the body at 0055a0c0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::BoundFuncDesc<class RBX::Instance,void __cdecl(void),0>;

// 004dbb40: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
#include <string>
#include <vector>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "ViewG3D2008/ViewG3D2008.h"

typedef boost::_bi::bind_t<void,boost::_mfi::mf1<void,RBX::ViewNew::ViewG3D,boost::shared_ptr<RBX::Instance> >,boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewG3D *>,boost::arg<1> > > F;
template boost::slot<boost::function<void (boost::shared_ptr<RBX::Instance>), std::allocator<void> > >::slot(const F&);
