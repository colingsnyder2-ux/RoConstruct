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
typedef void (__thiscall Ogre::RbxSceneManagerBase::*roc_t_0)(class Ogre::RenderQueueGroup *,enum Ogre::QueuedRenderableCollection::OrganisationMode);
roc_t_0 roc_keep_ee39bc1ade4005f5_0 = &Ogre::RbxSceneManagerBase::renderModulativeTextureShadowedQueueGroupObjects;
