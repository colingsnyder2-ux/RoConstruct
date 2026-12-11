// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_famA /I{headers}
// 2008-06 Creatable<Instance>::Deleter::operator() 00405e30 (inactive): Instance::predelete(obj) 0055b770, then delete obj.
// Scratch Instance.h makes the private static predelete(Instance*) reachable (the original Deleter has access to it).
#include "v8tree/Instance.h"

namespace RBX {
template<> void Creatable<Instance>::Deleter::operator()(Instance* instance)
{
    Instance::predelete(instance);
    delete instance;
}
}
