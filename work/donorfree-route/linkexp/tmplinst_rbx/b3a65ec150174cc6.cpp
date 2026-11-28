#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"
#include "v8datamodel/DataModel.h"
#include "util/Object.h"
#include "v8tree/Service.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::Reflection::Described<RBX::DataModel,RBX::sDataModel,RBX::NonFactoryProduct<RBX::ServiceProvider,RBX::sDataModel> >;
