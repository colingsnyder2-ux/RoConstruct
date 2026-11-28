#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "v8tree/Service.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/PartInstance.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::ServiceClient<RBX::FilteredSelection<RBX::PartInstance> >;
