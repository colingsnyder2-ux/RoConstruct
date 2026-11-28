#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"
#include "util/RunStateOwner.h"
#include "util/Object.h"
#include "v8tree/Instance.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::Reflection::Described<RBX::RunService,RBX::sRunService,RBX::FactoryProduct<RBX::RunService,RBX::Instance,RBX::sRunService> >;
