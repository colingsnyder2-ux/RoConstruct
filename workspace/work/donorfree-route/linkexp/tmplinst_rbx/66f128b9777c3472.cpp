#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "util/Object.h"
#include "v8datamodel/JointInstance.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {
template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className() { return Name::declare<N>(); }
template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::getClassName() const { return className(); }
}
template class RBX::NonFactoryProduct<RBX::JointInstance,&RBX::sAutoJoint>;
