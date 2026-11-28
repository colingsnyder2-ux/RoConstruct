#define OGRE_STATIC_LIB
#define private public
#define protected public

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
typedef enum Ogre::ClipResult (__thiscall Ogre::SceneManager::*roc_t_0)(class std::vector<class Ogre::Light *,class std::allocator<class Ogre::Light *> > const &,class Ogre::Camera const *);
roc_t_0 roc_keep_4ae35f3802d61e97_0 = &Ogre::SceneManager::buildAndSetScissor;
