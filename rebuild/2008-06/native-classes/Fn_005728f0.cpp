// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/_scratch_service
// 005728f0 Notifier<ServiceProvider,ServiceAdded>::raise(ServiceAdded) const as its own unit (hand-written; implicit inline event copy)
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/Events.h"
#include "v8tree/Service.h"

// INFERRED: the original copies the event with the implicit (inline) copy constructor; the header only declares it out of line
inline RBX::ServiceAdded::ServiceAdded(const ServiceAdded& o) : service(o.service) {}

template void RBX::Notifier<RBX::ServiceProvider,RBX::ServiceAdded>::raise(RBX::ServiceAdded)const;
