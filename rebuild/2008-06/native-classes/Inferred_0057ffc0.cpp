// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// 0057ffc0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/Feature.h"
#include "util/Name.h"

namespace RBX {

template boost::shared_ptr<MotorFeature> Creatable<Instance>::create<MotorFeature>();

}
