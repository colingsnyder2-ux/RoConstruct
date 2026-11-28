#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "util/Object.h"
#include "Network/NetworkSettings.h"
#include "v8datamodel/GlobalSettings.h"
#include "reflection/Metadata.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {
template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }
}
template class RBX::FactoryProduct<RBX::NetworkSettings,RBX::GlobalSettings::Item,&RBX::sNetworkSettings>::Creator;
