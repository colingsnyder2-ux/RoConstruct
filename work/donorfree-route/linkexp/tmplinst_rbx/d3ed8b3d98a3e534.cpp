#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "util/ComputeProp.h"
#include "util/Extents.h"
#include "v8datamodel/ModelInstance.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::ComputeProp<RBX::Extents,RBX::ModelInstance>;
