// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// R1 native: boost::shared_ptr<Script>(Script*, Creatable<Instance>::Deleter) 005a13c0 (171 B, enable_shared_from_this hookup).
#include "util/NativeContentProvider.h"
#include "script/Script.h"
#include "util/Object.h"
template boost::shared_ptr<RBX::Script> RBX::Creatable<RBX::Instance>::create<RBX::Script>();
