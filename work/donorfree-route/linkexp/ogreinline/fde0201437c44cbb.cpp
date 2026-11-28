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
typedef void (__thiscall Ogre::Technique::*roc_t_0)(enum Ogre::SceneBlendFactor,enum Ogre::SceneBlendFactor,enum Ogre::SceneBlendFactor,enum Ogre::SceneBlendFactor);
roc_t_0 roc_keep_fde0201437c44cbb_0 = &Ogre::Technique::setSeparateSceneBlending;
