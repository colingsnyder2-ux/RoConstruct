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
typedef void (__thiscall Ogre::RbxSceneManagerBase::*roc_t_0)(class Ogre::RenderOperation *,class Ogre::Pass *,class Ogre::Viewport *,class Ogre::Matrix4 const &,class Ogre::Matrix4 const &,class Ogre::Matrix4 const &,bool);
roc_t_0 roc_keep_aa3269f3d4f0db20_0 = &Ogre::RbxSceneManagerBase::manualRender;
