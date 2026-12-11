// =============================================================================
// AdornRbxGfxCtor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxgraphics/rbxgraphics/AdornRbxGfxCtor.cpp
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

#include "RbxGraphics/AdornRbxGfx2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include "OgreRbx/VRbxFont2008.h"
#include "OgreRbx/RbxEntity2008.h"
#include "OgreRbxNode/RbxSceneNode2008.h"
#include <OgreSceneManager.h>
#include <OgreMeshManager.h>
#include <OgreMaterialManager.h>
#include <stdio.h>

namespace RBX
{
    namespace LDraw2Lua { std::string resolveMapPath(const char*); }   // 0055d0b0
    extern Ogre::SharedPtr<Ogre::RbxFont> font2d;
    // INFERRED: name; 0097db28 counter behind the "a3dr%d" / "loff%d" names (post-increment, then loff uses counter - 1).
    int adornNodeCounter;

    AdornRbxGfx::AdornRbxGfx(Ogre::VisualEngine* context)
        : texture2d(""), explosionRoot(0), sparkleRoot(0)
    {
        visualEngine = context;
        if (font2d.isNull())
        {
            try
            {
                font2d = Ogre::RbxFont::fromFile(LDraw2Lua::resolveMapPath("Fonts\\comics.fnt"));
            }
            catch (std::exception&)
            {
            }
        }

        char name[8];
        _snprintf(name, 8, "a3dr%d", adornNodeCounter++);
        rootNode = visualEngine->sceneManager->createSceneNode(std::string(name));
        visualEngine->sceneManager->getRootSceneNode()->addChild(rootNode);

        renderNode = new Ogre::RbxSceneNode(visualEngine->sceneManager, std::string(name) + "opt");
        visualEngine->sceneManager->getRootSceneNode()->addChild(renderNode);

        entity = new Ogre::RbxEntity();
        entity->mVisibilityCulling = false;
        entity->mRecordHistory = false;
        entity->func_0067c510(&visualEngine->frameHistory);
        renderNode->attachObject(entity);

        Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().getByName("rbxdummymesh");
        if (mesh.isNull())
            mesh = Ogre::MeshManager::getSingleton().create("rbxdummymesh", "General");
        entity->setMesh(mesh);

        _snprintf(name, 8, "loff%d", adornNodeCounter - 1);
        solidMaterial = Ogre::MaterialManager::getSingleton().create(std::string(name), std::string("General"));
        solidMaterial->setLightingEnabled(false);
    }
}
