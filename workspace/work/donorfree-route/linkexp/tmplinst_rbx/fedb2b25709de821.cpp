#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "util/MarshaledListener.h"
#include "v8tree/Instance.h"
#include "v8tree/InstanceEvents.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::MarshaledListener<RBX::Instance,RBX::ChildAdded,RBX::Instance,RBX::ChildAdded>;
