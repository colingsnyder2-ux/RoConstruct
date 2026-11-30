// =============================================================================
// Vector3__ViewRbxGfxLifecycle2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__ViewRbxGfxLifecycle2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "RenderLib/ViewNew2008.h"
#include "RenderLib/RenderSceneNew2008.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Lighting2008.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/SphereMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/BrickMesh.h"
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/TorsoMesh.h"
namespace RBX { namespace ViewNew {
ViewRbxGfx::~ViewRbxGfx()
{
    sceneManager->clear();
    renderLibScene.reset();
    materialFactory.reset();
    textureManager.reset();
    ServiceProvider::find<Lighting>(dataModel.get()); // 004db574..004db578: call 004b3380 (find; it calls findServiceByClassName 00572a90, and create 004b3870 calls it)
    CylinderAlongXMesh::flushCache();
    SphereMesh::flushCache();
    PBBMesh::flushCache();
    BrickMesh::flushCache();
    WedgeMesh::flushCache();
    HeadMesh::flushCache();
    TorsoMesh::flushCache();
}
} }
