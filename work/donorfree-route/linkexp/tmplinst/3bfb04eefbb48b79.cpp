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
template class Ogre::IteratorWrapper<std::vector<Ogre::Pose *,std::allocator<Ogre::Pose *> >,std::_Vector_const_iterator<Ogre::Pose *,std::allocator<Ogre::Pose *> >,Ogre::Pose *>;
