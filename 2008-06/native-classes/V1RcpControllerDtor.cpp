// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// V1: G3D::ReferenceCountedPointer<RBX::Controller>::~ReferenceCountedPointer() 00502a70 (also the ComputeProp<..> dtor name).
#include "v8datamodel/PVInstance.h"
template class G3D::ReferenceCountedPointer<RBX::Controller>;
