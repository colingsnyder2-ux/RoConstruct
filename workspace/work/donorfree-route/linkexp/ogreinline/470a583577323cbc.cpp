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
typedef class Ogre::Pass const * (__thiscall Ogre::RbxSceneManagerBase::*roc_t_0)(class Ogre::Pass const *,bool,bool);
roc_t_0 roc_keep_470a583577323cbc_0 = &Ogre::RbxSceneManagerBase::_setPass;
