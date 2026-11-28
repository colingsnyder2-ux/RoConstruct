#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "reflection/reflection.h"
#include "v8datamodel/Selection.h"
#include "v8tree/Instance.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::DescribedCreatable<RBX::Selection,RBX::Instance,RBX::sSelection>;
