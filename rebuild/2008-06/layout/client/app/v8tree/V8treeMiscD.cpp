// 00491da0: boost machinery instantiated for the functor whose typeid the binary names here (functor_lane.py, no model)
// INFERRED: std::allocator<void> (boost default) over the byte-identical [('ctor', 'function', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "v8tree/Instance.h"

typedef boost::_bi::bind_t<void,void (*)(boost::shared_ptr<RBX::Instance>,boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > >),boost::_bi::list2<boost::_bi::value<boost::shared_ptr<RBX::Instance> >,boost::_bi::value<boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>,std::allocator<boost::shared_ptr<RBX::Instance> > > > > > > F;
template boost::slot<boost::function<void (), std::allocator<void> > >::slot(const F&);

// INFERRED: sub_00491ea0 (placeholder name for 00491ea0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8tree/Service.h"
#include "util/Name.h"

namespace RBX {
Instance* sub_00491ea0(Instance* p) {
    while (p) {
        if (ServiceProvider* q = dynamic_cast<ServiceProvider*>(p)) return q->find<Instance>();
        p = p->getParent();
    }
    return 0;
}
}

// INFERRED: sub_00491ef0 (placeholder name for 00491ef0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)

namespace RBX {

class ControllerService;

ControllerService* sub_00491ef0(Instance* p)
{
    while (p) {
        if (ServiceProvider* q = dynamic_cast<ServiceProvider*>(p))
            return q->find<ControllerService>();
        p = p->getParent();
    }
    return 0;
}

}

// 00559f50: explicit instantiation of the class the body at 00559f50 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Instance,class boost::shared_ptr<class RBX::Instance> __cdecl(void),0>;

// 0055a0c0: explicit instantiation of the class the body at 0055a0c0 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::BoundFuncDesc<class RBX::Instance,void __cdecl(void),0>;

namespace RBX
{
	boost::shared_ptr<Instance> ServiceProvider::findServiceByClassName(const Name& className) const
	{
		std::map<const Name*, boost::shared_ptr<Instance> >::const_iterator it = serviceMap.find(&className);
		if (it != serviceMap.end())
			return it->second;

		return boost::shared_ptr<Instance>();
	}
}
