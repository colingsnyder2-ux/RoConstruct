#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "security/SecurityContext.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class boost::thread_specific_ptr<RBX::Security::Context>;
