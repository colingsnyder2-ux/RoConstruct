// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "v8tree/Instance.h"
#include <boost/bind.hpp>

namespace RBX {
class Primitive;
typedef std::vector<Primitive*> PrimitiveList;
typedef void (*Collect)(boost::shared_ptr<Instance>, PrimitiveList&);
typedef boost::_bi::list2<boost::arg<1>, boost::reference_wrapper<PrimitiveList> > CollectArgs;
typedef boost::_bi::bind_t<void, Collect, CollectArgs> CollectBound;
template void Instance::visitDescendents<CollectBound>(CollectBound) const;
}
