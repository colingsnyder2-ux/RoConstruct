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
typedef void (__thiscall Ogre::SceneManager::*roc_t_0)(class Ogre::QueuedRenderableCollection const &,enum Ogre::QueuedRenderableCollection::OrganisationMode,bool,bool,class std::vector<class Ogre::Light *,class std::allocator<class Ogre::Light *> > const *);
roc_t_0 roc_keep_2a0932f04b4abc90_0 = &Ogre::SceneManager::renderTransparentShadowCasterObjects;
