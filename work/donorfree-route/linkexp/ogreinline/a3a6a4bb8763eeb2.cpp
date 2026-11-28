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
typedef bool (__thiscall Ogre::Technique::*roc_t_0)();
roc_t_0 roc_keep_a3a6a4bb8763eeb2_0 = &Ogre::Technique::checkManuallyOrganisedIlluminationPasses;
