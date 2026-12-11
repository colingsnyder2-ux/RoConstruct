#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "util/Object.h"
#include "Network/ClientProxy2008.h"
#include "Network/Peer2008.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {
template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }
}
template class RBX::FactoryProduct<RBX::Network::Server,RBX::Network::Peer,&RBX::Network::sServer>::Creator;
