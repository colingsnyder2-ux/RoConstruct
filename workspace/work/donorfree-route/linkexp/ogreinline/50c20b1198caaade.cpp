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
typedef void (__thiscall HeaderRecovery::*roc_t_0)(class Ogre::Renderable const *,class Ogre::Pass const *,bool,class std::vector<class Ogre::Light *,class std::allocator<class Ogre::Light *> > const *);
roc_t_0 roc_keep_50c20b1198caaade_0 = &HeaderRecovery::recover_renderSingleObject;
