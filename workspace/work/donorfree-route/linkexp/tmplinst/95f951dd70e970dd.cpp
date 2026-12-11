#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <deque>
#include <string>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <G3D/ReferenceCount.h>
#include <G3D/Vector3.h>
#include <Ogre.h>
#include <OgreStaticGeometry.h>
template class boost::multi_index::detail::ordered_index<boost::multi_index::member<S,K,8>,std::less<K>,boost::multi_index::detail::nth_layer<2,S,boost::multi_index::indexed_by<boost::multi_index::hashed_unique<Key,Hash,Equal,boost::mpl::na>,boost::multi_index::ordered_unique<boost::multi_index::member<S,K,8>,boost::mpl::na,boost::mpl::na>,boost::multi_index::ordered_non_unique<ObjectKey,boost::mpl::na,boost::mpl::na>,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na>,std::allocator<S> >,boost::mpl::vector0<boost::mpl::na>,boost::multi_index::detail::ordered_unique_tag>;
