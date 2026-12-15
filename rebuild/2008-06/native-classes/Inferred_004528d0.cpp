// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// 004528d0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/Visit.h"
#include "v8tree/Instance.h"
#include "util/Name.h"

namespace RBX {

template boost::shared_ptr<Visit> Creatable<Instance>::create<Visit>();

}
