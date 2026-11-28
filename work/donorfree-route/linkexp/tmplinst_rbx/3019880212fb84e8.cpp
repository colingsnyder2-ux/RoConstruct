#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "util/Utilities.h"
#include "reflection/Metadata.h"
#include "reflection/enumconverter.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::StringConverter<RBX::Reflection::EnumDescriptor::Item const *>;
