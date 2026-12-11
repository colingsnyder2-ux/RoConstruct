// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// R1 native: boost::shared_ptr<DataModel>(DataModel*, Creatable<Instance>::Deleter) 00576a70 (171 B).
#include "v8datamodel/DataModel.h"
#include "util/Object.h"
template boost::shared_ptr<RBX::DataModel> RBX::Creatable<RBX::Instance>::create<RBX::DataModel>();
