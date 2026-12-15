// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// Z3: Described<Camera, sCamera, FactoryProduct<Camera, Instance, sCamera>>::classDescriptor() 005cd590 (function-local static, 0x9798b8).
#include "v8datamodel/Camera.h"
namespace RBX { namespace Reflection {
template ClassDescriptor& Described<Camera, sCamera, FactoryProduct<Camera, Instance, sCamera> >::classDescriptor();
} }
