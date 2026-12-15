// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// Recovered: X2: 00576a70 boost::shared_ptr<DataModel>(DataModel*, Creatable<Instance>::Deleter), same code as exact 0045c0f0.
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/DataModel.h"
#include "util/Object.h"
template boost::shared_ptr<RBX::DataModel> RBX::Creatable<RBX::Instance>::create<RBX::DataModel>();
boost::shared_ptr<RBX::DataModel> x2_make(RBX::DataModel* p) { return boost::shared_ptr<RBX::DataModel>(p, RBX::Creatable<RBX::Instance>::Deleter()); }
