// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Out-of-line instances of the static ServiceProvider::find<T>(const Instance* context) template the 2008 exe emits:
// find<Workspace> 00491e50, find<Players> 00491d50 (walk the parent chain with RTDynamicCast to ServiceProvider, then the
// member find<T>()).
#include "v8tree/Service.h"
#include "v8datamodel/Workspace.h"
#include "Network/Players.h"

namespace RBX {
// Header declares the static member template without a body: walk up the parents until a ServiceProvider is found.
template<class Class> Class* ServiceProvider::find(const Instance* context)
{
    while (context) {
        const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(context);
        if (provider)
            return provider->find<Class>();
        context = context->getParent();
    }
    return 0;
}

template Workspace* ServiceProvider::find<Workspace>(const Instance*);
template Network::Players* ServiceProvider::find<Network::Players>(const Instance*);
}
