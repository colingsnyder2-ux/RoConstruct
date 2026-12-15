// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// W2: boost::shared_ptr<Script>::shared_ptr<Script, Creatable<Instance>::Deleter>(Script*, Deleter) 005a13c0, function instance forced by 3 call sites (explicit instantiation ICEs cl).
#include "script/Script.h"
typedef RBX::Creatable<RBX::Instance>::Deleter CreatableInstanceDeleter;
boost::shared_ptr<RBX::Script> mk(RBX::Script* s) { return boost::shared_ptr<RBX::Script>(s, CreatableInstanceDeleter()); }
boost::shared_ptr<RBX::Script> mk2(RBX::Script* s) { return boost::shared_ptr<RBX::Script>(s, CreatableInstanceDeleter()); }
boost::shared_ptr<RBX::Script> mk3(RBX::Script* s) { return boost::shared_ptr<RBX::Script>(s, CreatableInstanceDeleter()); }
