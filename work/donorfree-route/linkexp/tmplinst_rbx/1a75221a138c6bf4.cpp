#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "reflection/reflection.h"
#include "Network/ReplicatorMarker.h"
#include "reflection/Metadata.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::DescribedNonCreatable<RBX::Network::Marker,RBX::Reflection::DescribedBase,&RBX::Network::sMarker>;
