#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"
#include "util/ContentProvider.h"
#include "util/Object.h"
#include "v8tree/Instance.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::Reflection::Described<RBX::ContentProvider,&RBX::sContentProvider,RBX::NonFactoryProduct<RBX::Instance,&RBX::sContentProvider> >;
