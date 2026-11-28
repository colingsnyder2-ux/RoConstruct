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
template class Ogre::IteratorWrapper<std::list<Ogre::AnimationState *,std::allocator<Ogre::AnimationState *> >,std::list<Ogre::AnimationState *,std::allocator<Ogre::AnimationState *> >::_Const_iterator<1>,Ogre::AnimationState *>;
