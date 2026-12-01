// =============================================================================
// Vector3__ViewRbxGfxLighting2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__ViewRbxGfxLighting2008.cpp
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

#undef OGRE_NONCLIENT_BUILD
#include "OgreRbx/OgreException2008.h"
#define NOMINMAX
#include <winsock2.h>
#include "RenderLib/ViewNew2008.h"
#include "RenderLib/RenderSceneNew2008.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Lighting2008.h"
#include "util/standardout.h"
#include "OgreRbx/VisualEngine2008.h"
#include "OgreRbx/RbxSceneManager2008.h"
#include <OgreException.h>

void RBX::ViewNew::ViewRbxGfx::updateLighting(Ogre::VisualEngine* engine)
{
    if (lightingValid) return;
    Lighting* lighting = ServiceProvider::create<Lighting>(static_cast<ServiceProvider*>(dataModel.get()));
    if (!lighting->hasSky)
        engine->sceneManager->setSkyBox(false, "", 5000.0f);
    else if (!skyValid) {
        try {
            updateSkybox(engine);
            skyValid = true;
        } catch (Ogre::Exception& error) {
            // Original catch reads the base description without virtual dispatch.
            StandardOut::singleton()->print(MESSAGE_ERROR, "Failed to load sky box. %s", error.Ogre::Exception::getDescription().c_str());
        } catch (...) {
            StandardOut::singleton()->print(MESSAGE_ERROR, "Failed to load sky box");
        }
    }
    renderLibScene->presetLighting(G3D::ReferenceCountedPointer<G3D::Sky>(),
        lighting->skyParameters, lighting->ambientTop, lighting->ambientBottom);
    RenderNew::RenderScene* scene = dynamic_cast<RenderNew::RenderScene*>(renderLibScene.get());
    scene->colorClearValue = G3D::Color4(lighting->clearColor);
    scene->shadowColor = G3D::Color4(lighting->shadowColor);
    scene->colorShiftTop = G3D::Color3(lighting->colorShiftTop);
    scene->colorShiftBottom = G3D::Color3(lighting->colorShiftBottom);
    scene->brightness = lighting->brightness;
    scene->ambient = G3D::Color3(lighting->ambient);
    scene->lightingTerm0 = G3D::Vector3(lighting->mainDiffuse.r, lighting->mainDiffuse.g, lighting->mainDiffuse.b);
    scene->lightingTerm1 = G3D::Vector3(lighting->mainSpecular.r, lighting->mainSpecular.g, lighting->mainSpecular.b);
    scene->lightingTerm2 = G3D::Vector3(lighting->fillDiffuse.r, lighting->fillDiffuse.g, lighting->fillDiffuse.b);
    scene->lightingTerm3 = G3D::Vector3(lighting->fillSpecular.r, lighting->fillSpecular.g, lighting->fillSpecular.b);
    scene->lightingTerm4 = G3D::Vector3(lighting->fillScale.r, lighting->fillScale.g, lighting->fillScale.b);
    if (!static_cast<Ogre::RbxSceneManager*>(engine->sceneManager)->mRbxSky.isNull())
        static_cast<Ogre::RbxSceneManager*>(engine->sceneManager)->mRbxSky->setLighting(engine, lighting->skyParameters);
    lightingValid = true;
}
