// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// W2: scalar deleting destructors of FactoryProduct<> (ModelInstance 005837e0, SoundChannel 005b6e20, Lighting 005e1470), explicit instantiation.
#include "v8datamodel/ModelInstance.h"
namespace RBX {
	template class FactoryProduct<ModelInstance, PVInstance, sModel>;
}
