// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: sub_00491ef0 (placeholder name for 00491ef0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8tree/Service.h"
#include "v8tree/Instance.h"
#include "util/Name.h"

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
