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
template class Ogre::MapIteratorWrapper<std::map<unsigned int,Ogre::Vector3,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,Ogre::Vector3> > >,std::_Tree<std::_Tmap_traits<unsigned int,Ogre::Vector3,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,Ogre::Vector3> >,0> >::const_iterator>;
