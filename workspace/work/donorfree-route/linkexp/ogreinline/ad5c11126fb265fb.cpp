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
typedef void (__thiscall Ogre::SceneManager::*roc_t_0)(bool,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &,float,unsigned char,class Ogre::Quaternion const &,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_0 roc_keep_ad5c11126fb265fb_0 = &Ogre::SceneManager::_setSkyBox;
typedef void (__thiscall Ogre::SceneManager::*roc_t_1)(class Ogre::SceneManager::Listener *);
roc_t_1 roc_keep_ad5c11126fb265fb_1 = &Ogre::SceneManager::addListener;
typedef enum Ogre::ClipResult (__thiscall Ogre::SceneManager::*roc_t_2)(class std::vector<class Ogre::Light *,class std::allocator<class Ogre::Light *> > const &);
roc_t_2 roc_keep_ad5c11126fb265fb_2 = &Ogre::SceneManager::buildAndSetLightClip;
typedef enum Ogre::ClipResult (__thiscall Ogre::SceneManager::*roc_t_3)(class std::vector<class Ogre::Light *,class std::allocator<class Ogre::Light *> > const &,class Ogre::Camera const *);
roc_t_3 roc_keep_ad5c11126fb265fb_3 = &Ogre::SceneManager::buildAndSetScissor;
typedef void (__thiscall Ogre::SceneManager::*roc_t_4)(class Ogre::Light const *,class std::vector<class Ogre::Plane,class std::allocator<class Ogre::Plane> > &);
roc_t_4 roc_keep_ad5c11126fb265fb_4 = &Ogre::SceneManager::buildLightClip;
typedef void (__thiscall Ogre::SceneManager::*roc_t_5)(class Ogre::Light const *,class Ogre::Camera const *,struct Ogre::TRect<float> &);
roc_t_5 roc_keep_ad5c11126fb265fb_5 = &Ogre::SceneManager::buildScissor;
typedef class Ogre::SceneNode * (__thiscall Ogre::SceneManager::*roc_t_6)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_6 roc_keep_ad5c11126fb265fb_6 = &Ogre::SceneManager::createSceneNodeImpl;
typedef class Ogre::SceneNode * (__thiscall Ogre::SceneManager::*roc_t_7)();
roc_t_7 roc_keep_ad5c11126fb265fb_7 = &Ogre::SceneManager::createSceneNodeImpl;
typedef void (__thiscall Ogre::SceneManager::*roc_t_8)(class Ogre::SceneNode *);
roc_t_8 roc_keep_ad5c11126fb265fb_8 = &Ogre::SceneManager::destroySceneNode;
typedef void (__thiscall Ogre::SceneManager::*roc_t_9)(class Ogre::Viewport *);
roc_t_9 roc_keep_ad5c11126fb265fb_9 = &Ogre::SceneManager::firePostFindVisibleObjects;
typedef void (__thiscall Ogre::SceneManager::*roc_t_10)(class Ogre::Viewport *);
roc_t_10 roc_keep_ad5c11126fb265fb_10 = &Ogre::SceneManager::firePreFindVisibleObjects;
typedef void (__thiscall Ogre::SceneManager::*roc_t_11)(class Ogre::Light *,class Ogre::Camera *,unsigned int);
roc_t_11 roc_keep_ad5c11126fb265fb_11 = &Ogre::SceneManager::fireShadowTexturesPreCaster;
typedef class Ogre::SceneNode * (__thiscall Ogre::SceneManager::*roc_t_12)();
roc_t_12 roc_keep_ad5c11126fb265fb_12 = &Ogre::SceneManager::getRootSceneNode;
typedef void (__thiscall Ogre::SceneManager::*roc_t_13)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_13 roc_keep_ad5c11126fb265fb_13 = &Ogre::SceneManager::prepareWorldGeometry;
typedef void (__thiscall Ogre::SceneManager::*roc_t_14)(class Ogre::SceneManager::Listener *);
roc_t_14 roc_keep_ad5c11126fb265fb_14 = &Ogre::SceneManager::removeListener;
typedef void (__thiscall Ogre::SceneManager::*roc_t_15)(class Ogre::QueuedRenderableCollection const &,enum Ogre::QueuedRenderableCollection::OrganisationMode,bool,bool,class std::vector<class Ogre::Light *,class std::allocator<class Ogre::Light *> > const *);
roc_t_15 roc_keep_ad5c11126fb265fb_15 = &Ogre::SceneManager::renderObjects;
typedef void (__thiscall Ogre::SceneManager::*roc_t_16)(class Ogre::Light const *,class Ogre::Camera const *,bool);
roc_t_16 roc_keep_ad5c11126fb265fb_16 = &Ogre::SceneManager::renderShadowVolumesToStencil;
typedef void (__thiscall Ogre::SceneManager::*roc_t_17)(class Ogre::Renderable *,class Ogre::Pass const *,bool,bool,class std::vector<class Ogre::Light *,class std::allocator<class Ogre::Light *> > const *);
roc_t_17 roc_keep_ad5c11126fb265fb_17 = &Ogre::SceneManager::renderSingleObject;
typedef void (__thiscall Ogre::SceneManager::*roc_t_18)(class Ogre::QueuedRenderableCollection const &,enum Ogre::QueuedRenderableCollection::OrganisationMode,bool,bool,class std::vector<class Ogre::Light *,class std::allocator<class Ogre::Light *> > const *);
roc_t_18 roc_keep_ad5c11126fb265fb_18 = &Ogre::SceneManager::renderTransparentShadowCasterObjects;
typedef void (__thiscall Ogre::SceneManager::*roc_t_19)();
roc_t_19 roc_keep_ad5c11126fb265fb_19 = &Ogre::SceneManager::resetLightClip;
typedef void (__thiscall Ogre::SceneManager::*roc_t_20)();
roc_t_20 roc_keep_ad5c11126fb265fb_20 = &Ogre::SceneManager::resetScissor;
typedef void (__thiscall Ogre::SceneManager::*roc_t_21)(bool);
roc_t_21 roc_keep_ad5c11126fb265fb_21 = &Ogre::SceneManager::setCameraRelativeRendering;
typedef void (__thiscall Ogre::SceneManager::*roc_t_22)(bool);
roc_t_22 roc_keep_ad5c11126fb265fb_22 = &Ogre::SceneManager::setFlipCullingOnNegativeScale;
typedef void (__thiscall Ogre::SceneManager::*roc_t_23)(bool);
roc_t_23 roc_keep_ad5c11126fb265fb_23 = &Ogre::SceneManager::setNormaliseNormalsOnScale;
typedef void (__thiscall Ogre::SceneManager::*roc_t_24)(enum Ogre::Light::LightTypes,unsigned int);
roc_t_24 roc_keep_ad5c11126fb265fb_24 = &Ogre::SceneManager::setShadowTextureCountPerLightType;
typedef void (__thiscall Ogre::SceneManager::*roc_t_25)(bool);
roc_t_25 roc_keep_ad5c11126fb265fb_25 = &Ogre::SceneManager::setShadowUseLightClipPlanes;
