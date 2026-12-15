// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "v8datamodel/Clothing.h"

// INFERRED: Creatable<Instance>::create<T>() is defined generically in the header as
// shared_ptr<T>(new T(), Deleter()). An explicit instantiation emits the 2008 code for T = Shirt.
template boost::shared_ptr<RBX::Shirt> RBX::Creatable<RBX::Instance>::create<RBX::Shirt>();
