// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: sub_006174e0 (placeholder name for 006174e0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8tree/Instance.h"
#include "v8tree/Service.h"
#include "v8datamodel/Selection.h"
#include "util/Name.h"

namespace RBX {

Selection* sub_006174e0(Instance* p)
{
    while (p) {
        if (ServiceProvider* q = dynamic_cast<ServiceProvider*>(p))
            return q->find<Selection>();
        p = p->parent;
    }
    return 0;
}

}
