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
template class std::_Tree<std::_Tmap_traits<unsigned long,Ogre::SharedPtr<Ogre::Resource>,std::less<unsigned long>,std::allocator<std::pair<unsigned long const ,Ogre::SharedPtr<Ogre::Resource> > >,0> >;
