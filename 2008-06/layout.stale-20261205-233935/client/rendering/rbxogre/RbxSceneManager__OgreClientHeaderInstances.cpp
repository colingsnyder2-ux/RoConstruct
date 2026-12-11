// =============================================================================
// RbxSceneManager__OgreClientHeaderInstances.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/RbxSceneManager__OgreClientHeaderInstances.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "OgreDataStream.h"
#include "OgreResource.h"
#include "OgreGpuProgram.h"
#include "OgreShadowCameraSetup.h"
#include "OgreCamera.h"
#include "OgreSceneNode.h"
#include "OgreManualObject.h"
#include "OgreRenderQueue.h"
#include "OgreSceneManager.h"
#include "OgreRectangle2D.h"
#include "OgreAnimation.h"
#include "OgreStaticGeometry.h"
#include "OgreInstancedGeometry.h"
#include "OgreRbx/RbxSky2008.h"

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class Ogre::SharedPtr<Ogre::Resource>;
template class Ogre::SharedPtr<Ogre::DataStream>;
template class Ogre::SharedPtr<Ogre::GpuProgramParameters>;
template class Ogre::SharedPtr<Ogre::ShadowCameraSetup>;
template class Ogre::SharedPtr<Ogre::RbxSky>;     // 0068dec0 stores vtable 0084ec3c

// INFERRED: the exe's callers construct and delete these imported classes locally; deleting through the exact
// static type makes the compiler emit the local scalar deleting destructor the binary has.
void ogre_client_delete_memory_stream(Ogre::MemoryDataStream* stream) { delete stream; }
void ogre_client_delete_file_stream(Ogre::FileStreamDataStream* stream) { delete stream; }
void ogre_client_delete_camera(Ogre::Camera* camera) { delete camera; }
void ogre_client_delete_scene_node(Ogre::SceneNode* node) { delete node; }
void ogre_client_delete_manual_object(Ogre::ManualObject* object) { delete object; }
void ogre_client_delete_render_queue(Ogre::RenderQueue* queue) { delete queue; }
void ogre_client_delete_rectangle(Ogre::Rectangle2D* rectangle) { delete rectangle; }
void ogre_client_delete_animation(Ogre::Animation* animation) { delete animation; }
void ogre_client_delete_static_geometry(Ogre::StaticGeometry* geometry) { delete geometry; }
void ogre_client_delete_instanced_geometry(Ogre::InstancedGeometry* geometry) { delete geometry; }
void ogre_client_delete_ray_query(Ogre::DefaultRaySceneQuery* query) { delete query; }
void ogre_client_delete_box_query(Ogre::DefaultAxisAlignedBoxSceneQuery* query) { delete query; }
void ogre_client_delete_sphere_query(Ogre::DefaultSphereSceneQuery* query) { delete query; }
void ogre_client_delete_volume_query(Ogre::DefaultPlaneBoundedVolumeListSceneQuery* query) { delete query; }
void ogre_client_delete_intersection_query(Ogre::DefaultIntersectionSceneQuery* query) { delete query; }
