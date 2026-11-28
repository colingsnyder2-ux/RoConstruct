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
template class boost::multi_index::multi_index_container<ReceiverNativeNugget,boost::multi_index::indexed_by<boost::multi_index::hashed_unique<boost::multi_index::member<ReceiverNativeNugget,boost::shared_ptr<RBX::PartInstance>,0>,ReceiverPartHash,boost::mpl::na,boost::mpl::na>,boost::multi_index::ordered_non_unique<boost::multi_index::member<ReceiverNativeNugget,unsigned int,8>,boost::mpl::na,boost::mpl::na>,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na>,std::allocator<ReceiverNativeNugget> >;
