#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"
#include "v8datamodel/PartInstance.h"
#include "util/Object.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::Reflection::Described<RBX::PartInstance,RBX::sPart,RBX::FactoryProduct<RBX::PartInstance,RBX::PVInstance,RBX::sPart> >;
