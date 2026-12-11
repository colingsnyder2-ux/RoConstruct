// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 00583ee0 = RBX::ComputeProp<Extents, ModelInstance>::ComputeProp(ModelInstance*, Extents (ModelInstance::*)() const).
#include "v8datamodel/ModelInstance.h"
template class RBX::ComputeProp<RBX::Extents, RBX::ModelInstance>;
