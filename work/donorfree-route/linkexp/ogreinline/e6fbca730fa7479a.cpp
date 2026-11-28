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
typedef class std::vector<class Ogre::ShadowCaster *,class std::allocator<class Ogre::ShadowCaster *> > const & (__thiscall Ogre::RbxSceneManagerBase::*roc_t_0)(class Ogre::Light const *,class Ogre::Camera const *);
roc_t_0 roc_keep_e6fbca730fa7479a_0 = &Ogre::RbxSceneManagerBase::findShadowCastersForLight;
