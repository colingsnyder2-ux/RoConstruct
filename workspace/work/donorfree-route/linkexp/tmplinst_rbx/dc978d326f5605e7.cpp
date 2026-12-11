#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"
#include "reflection/enumconverter.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class boost::checked_deleter<RBX::Reflection::EnumDescriptor::Item const >;
