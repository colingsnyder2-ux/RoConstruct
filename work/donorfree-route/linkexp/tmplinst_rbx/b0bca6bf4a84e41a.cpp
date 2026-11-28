#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "reflection/reflection.h"
#include "v8datamodel/GlobalSettings.h"
#include "v8tree/Service.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::DescribedNonCreatable<RBX::GlobalSettings,RBX::ServiceProvider,RBX::sGlobalSettings>;
