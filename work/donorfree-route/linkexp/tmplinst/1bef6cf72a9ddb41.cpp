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
template class boost::multi_index::detail::hashed_index<boost::multi_index::member<PhysicsRecord,boost::shared_ptr<void>,0>,PartHash,std::equal_to<boost::shared_ptr<void> >,boost::multi_index::detail::nth_layer<1,PhysicsRecord,boost::multi_index::indexed_by<boost::multi_index::hashed_unique<boost::multi_index::member<PhysicsRecord,boost::shared_ptr<void>,0>,PartHash,boost::mpl::na,boost::mpl::na>,boost::multi_index::ordered_non_unique<boost::multi_index::member<PhysicsRecord,double,8>,std::greater<double>,boost::mpl::na>,boost::multi_index::ordered_non_unique<boost::multi_index::member<PhysicsRecord,int,68>,boost::mpl::na,boost::mpl::na>,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na,boost::mpl::na>,std::allocator<PhysicsRecord> >,boost::mpl::vector0<boost::mpl::na>,boost::multi_index::detail::hashed_unique_tag>;
