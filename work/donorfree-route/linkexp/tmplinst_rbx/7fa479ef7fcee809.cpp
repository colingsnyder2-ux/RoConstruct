#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "v8datamodel/PartInstance.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {

}
template class boost::multi_index::detail::hashed_index<PhysicsPartKey,boost::hash<RBX::PartInstance *>,std::equal_to<RBX::PartInstance *>,boost::multi_index::detail::nth_layer<1,PhysicsNativeKeyValue,boost::multi_index::indexed_by<boost::multi_index::hashed_unique<PhysicsPartKey,boost::mpl::na,boost::mpl::na,boost::mpl::na>,boost::multi_index::ordered_non_unique<boost::multi_index::member<PhysicsNativeKeyValue,double,8>,std::greater<double>,boost::mpl::na>,boost::multi_index::ordered_non_unique<boost::multi_index::member<PhysicsNativeKeyValue,int,68>,boost::mpl::na,boost::mpl::na>,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na>,std::allocator<PhysicsNativeKeyValue> >,boost::mpl::vector0<boost::mpl::na>,boost::multi_index::detail::hashed_unique_tag>;
