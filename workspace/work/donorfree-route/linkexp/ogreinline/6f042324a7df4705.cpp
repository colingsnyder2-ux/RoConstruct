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
typedef void (__thiscall HeaderRecovery::*roc_t_0)(class Ogre::Camera *,struct Ogre::VisibleObjectsBoundsInfo *,bool);
roc_t_0 roc_keep_6f042324a7df4705_0 = &HeaderRecovery::recover__findVisibleObjects;
typedef void (__thiscall HeaderRecovery::*roc_t_1)(class Ogre::Pass *,class Ogre::Renderable *,bool);
roc_t_1 roc_keep_6f042324a7df4705_1 = &HeaderRecovery::recover__injectRenderWithPass;
typedef void (__thiscall HeaderRecovery::*roc_t_2)(class Ogre::SceneNode *,bool);
roc_t_2 roc_keep_6f042324a7df4705_2 = &HeaderRecovery::recover__notifyAutotrackingSceneNode;
typedef void (__thiscall HeaderRecovery::*roc_t_3)(class Ogre::Vector3 const &,float,class std::vector<class Ogre::Light *,class std::allocator<class Ogre::Light *> > &);
roc_t_3 roc_keep_6f042324a7df4705_3 = &HeaderRecovery::recover__populateLightList;
typedef void (__thiscall HeaderRecovery::*roc_t_4)(class Ogre::Camera *);
roc_t_4 roc_keep_6f042324a7df4705_4 = &HeaderRecovery::recover__queueSkiesForRendering;
typedef void (__thiscall HeaderRecovery::*roc_t_5)(class Ogre::RenderQueueGroup *,enum Ogre::QueuedRenderableCollection::OrganisationMode);
roc_t_5 roc_keep_6f042324a7df4705_5 = &HeaderRecovery::recover__renderQueueGroupObjects;
typedef void (__thiscall HeaderRecovery::*roc_t_6)(class Ogre::Camera *,class Ogre::Viewport *,bool);
roc_t_6 roc_keep_6f042324a7df4705_6 = &HeaderRecovery::recover__renderScene;
typedef void (__thiscall HeaderRecovery::*roc_t_7)(class Ogre::RenderSystem *);
roc_t_7 roc_keep_6f042324a7df4705_7 = &HeaderRecovery::recover__setDestinationRenderSystem;
typedef class Ogre::Pass const * (__thiscall HeaderRecovery::*roc_t_8)(class Ogre::Pass const *,bool,bool);
roc_t_8 roc_keep_6f042324a7df4705_8 = &HeaderRecovery::recover__setPass;
typedef void (__thiscall HeaderRecovery::*roc_t_9)(class Ogre::Camera *);
roc_t_9 roc_keep_6f042324a7df4705_9 = &HeaderRecovery::recover__updateSceneGraph;
typedef void (__thiscall HeaderRecovery::*roc_t_10)(class Ogre::RenderQueueListener *);
roc_t_10 roc_keep_6f042324a7df4705_10 = &HeaderRecovery::recover_addRenderQueueListener;
typedef void (__thiscall HeaderRecovery::*roc_t_11)(class Ogre::ShadowListener *);
roc_t_11 roc_keep_6f042324a7df4705_11 = &HeaderRecovery::recover_addShadowListener;
typedef class Ogre::Animation * (__thiscall HeaderRecovery::*roc_t_12)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &,float);
roc_t_12 roc_keep_6f042324a7df4705_12 = &HeaderRecovery::recover_createAnimation;
typedef class Ogre::AnimationState * (__thiscall HeaderRecovery::*roc_t_13)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_13 roc_keep_6f042324a7df4705_13 = &HeaderRecovery::recover_createAnimationState;
typedef class Ogre::BillboardChain * (__thiscall HeaderRecovery::*roc_t_14)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_14 roc_keep_6f042324a7df4705_14 = &HeaderRecovery::recover_createBillboardChain;
typedef class Ogre::BillboardSet * (__thiscall HeaderRecovery::*roc_t_15)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &,unsigned int);
roc_t_15 roc_keep_6f042324a7df4705_15 = &HeaderRecovery::recover_createBillboardSet;
typedef class Ogre::Camera * (__thiscall HeaderRecovery::*roc_t_16)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_16 roc_keep_6f042324a7df4705_16 = &HeaderRecovery::recover_createCamera;
typedef class Ogre::Entity * (__thiscall HeaderRecovery::*roc_t_17)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_17 roc_keep_6f042324a7df4705_17 = &HeaderRecovery::recover_createEntity;
typedef class Ogre::Entity * (__thiscall HeaderRecovery::*roc_t_18)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &,enum Ogre::SceneManager::PrefabType);
roc_t_18 roc_keep_6f042324a7df4705_18 = &HeaderRecovery::recover_createEntity;
typedef class Ogre::InstancedGeometry * (__thiscall HeaderRecovery::*roc_t_19)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_19 roc_keep_6f042324a7df4705_19 = &HeaderRecovery::recover_createInstancedGeometry;
typedef class Ogre::Light * (__thiscall HeaderRecovery::*roc_t_20)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_20 roc_keep_6f042324a7df4705_20 = &HeaderRecovery::recover_createLight;
typedef class Ogre::ManualObject * (__thiscall HeaderRecovery::*roc_t_21)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_21 roc_keep_6f042324a7df4705_21 = &HeaderRecovery::recover_createManualObject;
typedef class Ogre::ParticleSystem * (__thiscall HeaderRecovery::*roc_t_22)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_22 roc_keep_6f042324a7df4705_22 = &HeaderRecovery::recover_createParticleSystem;
typedef class Ogre::ParticleSystem * (__thiscall HeaderRecovery::*roc_t_23)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &,unsigned int,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_23 roc_keep_6f042324a7df4705_23 = &HeaderRecovery::recover_createParticleSystem;
typedef class Ogre::RibbonTrail * (__thiscall HeaderRecovery::*roc_t_24)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_24 roc_keep_6f042324a7df4705_24 = &HeaderRecovery::recover_createRibbonTrail;
typedef class Ogre::SceneNode * (__thiscall HeaderRecovery::*roc_t_25)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_25 roc_keep_6f042324a7df4705_25 = &HeaderRecovery::recover_createSceneNode;
typedef class Ogre::SceneNode * (__thiscall HeaderRecovery::*roc_t_26)();
roc_t_26 roc_keep_6f042324a7df4705_26 = &HeaderRecovery::recover_createSceneNode;
typedef class Ogre::MeshPtr (__thiscall HeaderRecovery::*roc_t_27)(enum Ogre::SceneManager::BoxPlane,float,class Ogre::Quaternion const &,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_27 roc_keep_6f042324a7df4705_27 = &HeaderRecovery::recover_createSkyboxPlane;
typedef class Ogre::MeshPtr (__thiscall HeaderRecovery::*roc_t_28)(enum Ogre::SceneManager::BoxPlane,float,float,float,class Ogre::Quaternion const &,int,int,int,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_28 roc_keep_6f042324a7df4705_28 = &HeaderRecovery::recover_createSkydomePlane;
typedef class Ogre::StaticGeometry * (__thiscall HeaderRecovery::*roc_t_29)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_29 roc_keep_6f042324a7df4705_29 = &HeaderRecovery::recover_createStaticGeometry;
typedef class Ogre::Pass const * (__thiscall HeaderRecovery::*roc_t_30)(class Ogre::Pass const *);
roc_t_30 roc_keep_6f042324a7df4705_30 = &HeaderRecovery::recover_deriveShadowCasterPass;
typedef class Ogre::Pass const * (__thiscall HeaderRecovery::*roc_t_31)(class Ogre::Pass const *);
roc_t_31 roc_keep_6f042324a7df4705_31 = &HeaderRecovery::recover_deriveShadowReceiverPass;
typedef void (__thiscall HeaderRecovery::*roc_t_32)(class Ogre::BillboardChain *);
roc_t_32 roc_keep_6f042324a7df4705_32 = &HeaderRecovery::recover_destroyBillboardChain;
typedef void (__thiscall HeaderRecovery::*roc_t_33)(class Ogre::BillboardSet *);
roc_t_33 roc_keep_6f042324a7df4705_33 = &HeaderRecovery::recover_destroyBillboardSet;
typedef void (__thiscall HeaderRecovery::*roc_t_34)(class Ogre::Camera *);
roc_t_34 roc_keep_6f042324a7df4705_34 = &HeaderRecovery::recover_destroyCamera;
typedef void (__thiscall HeaderRecovery::*roc_t_35)(class Ogre::Entity *);
roc_t_35 roc_keep_6f042324a7df4705_35 = &HeaderRecovery::recover_destroyEntity;
typedef void (__thiscall HeaderRecovery::*roc_t_36)(class Ogre::InstancedGeometry *);
roc_t_36 roc_keep_6f042324a7df4705_36 = &HeaderRecovery::recover_destroyInstancedGeometry;
typedef void (__thiscall HeaderRecovery::*roc_t_37)(class Ogre::Light *);
roc_t_37 roc_keep_6f042324a7df4705_37 = &HeaderRecovery::recover_destroyLight;
typedef void (__thiscall HeaderRecovery::*roc_t_38)(class Ogre::ManualObject *);
roc_t_38 roc_keep_6f042324a7df4705_38 = &HeaderRecovery::recover_destroyManualObject;
typedef void (__thiscall HeaderRecovery::*roc_t_39)(class Ogre::MovableObject *);
roc_t_39 roc_keep_6f042324a7df4705_39 = &HeaderRecovery::recover_destroyMovableObject;
typedef void (__thiscall HeaderRecovery::*roc_t_40)(class Ogre::ParticleSystem *);
roc_t_40 roc_keep_6f042324a7df4705_40 = &HeaderRecovery::recover_destroyParticleSystem;
typedef void (__thiscall HeaderRecovery::*roc_t_41)(class Ogre::SceneQuery *);
roc_t_41 roc_keep_6f042324a7df4705_41 = &HeaderRecovery::recover_destroyQuery;
typedef void (__thiscall HeaderRecovery::*roc_t_42)(class Ogre::RibbonTrail *);
roc_t_42 roc_keep_6f042324a7df4705_42 = &HeaderRecovery::recover_destroyRibbonTrail;
typedef void (__thiscall HeaderRecovery::*roc_t_43)(class Ogre::StaticGeometry *);
roc_t_43 roc_keep_6f042324a7df4705_43 = &HeaderRecovery::recover_destroyStaticGeometry;
typedef void (__thiscall HeaderRecovery::*roc_t_44)(class Ogre::MovableObject *);
roc_t_44 roc_keep_6f042324a7df4705_44 = &HeaderRecovery::recover_extractMovableObject;
typedef void (__thiscall HeaderRecovery::*roc_t_45)(class Ogre::Camera const *);
roc_t_45 roc_keep_6f042324a7df4705_45 = &HeaderRecovery::recover_findLightsAffectingFrustum;
typedef void (__thiscall HeaderRecovery::*roc_t_46)(class Ogre::Light *,class Ogre::Camera *);
roc_t_46 roc_keep_6f042324a7df4705_46 = &HeaderRecovery::recover_fireShadowTexturesPreCaster;
typedef void (__thiscall HeaderRecovery::*roc_t_47)(class Ogre::Light *,class Ogre::Frustum *);
roc_t_47 roc_keep_6f042324a7df4705_47 = &HeaderRecovery::recover_fireShadowTexturesPreReceiver;
typedef class Ogre::RenderQueue * (__thiscall HeaderRecovery::*roc_t_48)();
roc_t_48 roc_keep_6f042324a7df4705_48 = &HeaderRecovery::recover_getRenderQueue;
typedef class Ogre::TexturePtr const & (__thiscall HeaderRecovery::*roc_t_49)(unsigned int);
roc_t_49 roc_keep_6f042324a7df4705_49 = &HeaderRecovery::recover_getShadowTexture;
typedef enum Ogre::SceneManager::SpecialCaseRenderQueueMode (__thiscall HeaderRecovery::*roc_t_50)();
roc_t_50 roc_keep_6f042324a7df4705_50 = &HeaderRecovery::recover_getSpecialCaseRenderQueueMode;
typedef struct Ogre::ViewPoint (__thiscall HeaderRecovery::*roc_t_51)(bool);
roc_t_51 roc_keep_6f042324a7df4705_51 = &HeaderRecovery::recover_getSuggestedViewpoint;
typedef void (__thiscall HeaderRecovery::*roc_t_52)(class Ogre::MovableObject *);
roc_t_52 roc_keep_6f042324a7df4705_52 = &HeaderRecovery::recover_injectMovableObject;
typedef void (__thiscall HeaderRecovery::*roc_t_53)(class Ogre::RenderOperation *,class Ogre::Pass *,class Ogre::Viewport *,class Ogre::Matrix4 const &,class Ogre::Matrix4 const &,class Ogre::Matrix4 const &,bool);
roc_t_53 roc_keep_6f042324a7df4705_53 = &HeaderRecovery::recover_manualRender;
typedef void (__thiscall HeaderRecovery::*roc_t_54)(class Ogre::Camera *,class Ogre::Viewport *);
roc_t_54 roc_keep_6f042324a7df4705_54 = &HeaderRecovery::recover_prepareShadowTextures;
typedef void (__thiscall HeaderRecovery::*roc_t_55)(class Ogre::RenderQueueListener *);
roc_t_55 roc_keep_6f042324a7df4705_55 = &HeaderRecovery::recover_removeRenderQueueListener;
typedef void (__thiscall HeaderRecovery::*roc_t_56)(class Ogre::ShadowListener *);
roc_t_56 roc_keep_6f042324a7df4705_56 = &HeaderRecovery::recover_removeShadowListener;
typedef void (__thiscall HeaderRecovery::*roc_t_57)(class Ogre::RenderQueueGroup *,enum Ogre::QueuedRenderableCollection::OrganisationMode);
roc_t_57 roc_keep_6f042324a7df4705_57 = &HeaderRecovery::recover_renderAdditiveStencilShadowedQueueGroupObjects;
typedef void (__thiscall HeaderRecovery::*roc_t_58)(class Ogre::RenderQueueGroup *,enum Ogre::QueuedRenderableCollection::OrganisationMode);
roc_t_58 roc_keep_6f042324a7df4705_58 = &HeaderRecovery::recover_renderAdditiveTextureShadowedQueueGroupObjects;
typedef void (__thiscall HeaderRecovery::*roc_t_59)(class Ogre::RenderQueueGroup *,enum Ogre::QueuedRenderableCollection::OrganisationMode);
roc_t_59 roc_keep_6f042324a7df4705_59 = &HeaderRecovery::recover_renderBasicQueueGroupObjects;
typedef void (__thiscall HeaderRecovery::*roc_t_60)(class Ogre::RenderQueueGroup *,enum Ogre::QueuedRenderableCollection::OrganisationMode);
roc_t_60 roc_keep_6f042324a7df4705_60 = &HeaderRecovery::recover_renderModulativeStencilShadowedQueueGroupObjects;
typedef void (__thiscall HeaderRecovery::*roc_t_61)(class Ogre::RenderQueueGroup *,enum Ogre::QueuedRenderableCollection::OrganisationMode);
roc_t_61 roc_keep_6f042324a7df4705_61 = &HeaderRecovery::recover_renderModulativeTextureShadowedQueueGroupObjects;
typedef void (__thiscall HeaderRecovery::*roc_t_62)(class Ogre::QueuedRenderableCollection const &,enum Ogre::QueuedRenderableCollection::OrganisationMode,bool,class std::vector<class Ogre::Light *,class std::allocator<class Ogre::Light *> > const *);
roc_t_62 roc_keep_6f042324a7df4705_62 = &HeaderRecovery::recover_renderObjects;
typedef void (__thiscall HeaderRecovery::*roc_t_63)(class Ogre::Light const *,class Ogre::Camera const *);
roc_t_63 roc_keep_6f042324a7df4705_63 = &HeaderRecovery::recover_renderShadowVolumesToStencil;
typedef void (__thiscall HeaderRecovery::*roc_t_64)(class Ogre::Renderable const *,class Ogre::Pass const *,bool,class std::vector<class Ogre::Light *,class std::allocator<class Ogre::Light *> > const *);
roc_t_64 roc_keep_6f042324a7df4705_64 = &HeaderRecovery::recover_renderSingleObject;
typedef void (__thiscall HeaderRecovery::*roc_t_65)(class Ogre::RenderQueueGroup *,enum Ogre::QueuedRenderableCollection::OrganisationMode);
roc_t_65 roc_keep_6f042324a7df4705_65 = &HeaderRecovery::recover_renderTextureShadowCasterQueueGroupObjects;
typedef void (__thiscall HeaderRecovery::*roc_t_66)(class Ogre::RenderQueueGroup *,enum Ogre::QueuedRenderableCollection::OrganisationMode);
roc_t_66 roc_keep_6f042324a7df4705_66 = &HeaderRecovery::recover_renderTextureShadowReceiverQueueGroupObjects;
typedef void (__thiscall HeaderRecovery::*roc_t_67)(class Ogre::QueuedRenderableCollection const &,enum Ogre::QueuedRenderableCollection::OrganisationMode,bool,class std::vector<class Ogre::Light *,class std::allocator<class Ogre::Light *> > const *);
roc_t_67 roc_keep_6f042324a7df4705_67 = &HeaderRecovery::recover_renderTransparentShadowCasterObjects;
typedef void (__thiscall HeaderRecovery::*roc_t_68)(class Ogre::RenderQueueInvocationSequence *);
roc_t_68 roc_keep_6f042324a7df4705_68 = &HeaderRecovery::recover_renderVisibleObjectsCustomSequence;
typedef void (__thiscall HeaderRecovery::*roc_t_69)(class Ogre::ColourValue const &);
roc_t_69 roc_keep_6f042324a7df4705_69 = &HeaderRecovery::recover_setAmbientLight;
typedef void (__thiscall HeaderRecovery::*roc_t_70)(enum Ogre::FogMode,class Ogre::ColourValue const &,float,float,float);
roc_t_70 roc_keep_6f042324a7df4705_70 = &HeaderRecovery::recover_setFog;
typedef void (__thiscall HeaderRecovery::*roc_t_71)(class Ogre::SceneManager::SceneMgrQueuedRenderableVisitor *);
roc_t_71 roc_keep_6f042324a7df4705_71 = &HeaderRecovery::recover_setQueuedRenderableVisitor;
typedef void (__thiscall HeaderRecovery::*roc_t_72)(class Ogre::ColourValue const &);
roc_t_72 roc_keep_6f042324a7df4705_72 = &HeaderRecovery::recover_setShadowColour;
typedef void (__thiscall HeaderRecovery::*roc_t_73)(enum Ogre::ShadowTechnique);
roc_t_73 roc_keep_6f042324a7df4705_73 = &HeaderRecovery::recover_setShadowTechnique;
typedef void (__thiscall HeaderRecovery::*roc_t_74)(unsigned int,struct Ogre::ShadowTextureConfig const &);
roc_t_74 roc_keep_6f042324a7df4705_74 = &HeaderRecovery::recover_setShadowTextureConfig;
typedef void (__thiscall HeaderRecovery::*roc_t_75)(unsigned int,unsigned short,unsigned short,enum Ogre::PixelFormat);
roc_t_75 roc_keep_6f042324a7df4705_75 = &HeaderRecovery::recover_setShadowTextureConfig;
typedef void (__thiscall HeaderRecovery::*roc_t_76)(enum Ogre::PixelFormat);
roc_t_76 roc_keep_6f042324a7df4705_76 = &HeaderRecovery::recover_setShadowTexturePixelFormat;
typedef void (__thiscall HeaderRecovery::*roc_t_77)(unsigned short,unsigned short,enum Ogre::PixelFormat);
roc_t_77 roc_keep_6f042324a7df4705_77 = &HeaderRecovery::recover_setShadowTextureSettings;
typedef void (__thiscall HeaderRecovery::*roc_t_78)(bool,class Ogre::Plane const &,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &,float,float,bool,float,int,int,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_78 roc_keep_6f042324a7df4705_78 = &HeaderRecovery::recover_setSkyPlane;
typedef void (__thiscall HeaderRecovery::*roc_t_79)(enum Ogre::SceneManager::SpecialCaseRenderQueueMode);
roc_t_79 roc_keep_6f042324a7df4705_79 = &HeaderRecovery::recover_setSpecialCaseRenderQueueMode;
typedef void (__thiscall HeaderRecovery::*roc_t_80)(class Ogre::Viewport *);
roc_t_80 roc_keep_6f042324a7df4705_80 = &HeaderRecovery::recover_setViewport;
typedef void (__thiscall HeaderRecovery::*roc_t_81)(class Ogre::RenderQueueGroup *,bool,bool);
roc_t_81 roc_keep_6f042324a7df4705_81 = &HeaderRecovery::recover_updateRenderQueueGroupSplitOptions;
typedef void (__thiscall HeaderRecovery::*roc_t_82)(class Ogre::Renderable const *);
roc_t_82 roc_keep_6f042324a7df4705_82 = &HeaderRecovery::recover_useRenderableViewProjMode;
typedef bool (__thiscall HeaderRecovery::*roc_t_83)(class Ogre::Pass const *);
roc_t_83 roc_keep_6f042324a7df4705_83 = &HeaderRecovery::recover_validatePassForRendering;
typedef bool (__thiscall HeaderRecovery::*roc_t_84)(class Ogre::Pass const *,class Ogre::Renderable const *);
roc_t_84 roc_keep_6f042324a7df4705_84 = &HeaderRecovery::recover_validateRenderableForRendering;
