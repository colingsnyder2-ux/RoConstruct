#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"
#include "script/ScriptContext.h"
#include "util/Object.h"
#include "v8tree/Instance.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class RBX::Reflection::Described<RBX::ScriptContext,RBX::sScriptContext,RBX::FactoryProduct<RBX::ScriptContext,RBX::Instance,RBX::sScriptContext> >;
