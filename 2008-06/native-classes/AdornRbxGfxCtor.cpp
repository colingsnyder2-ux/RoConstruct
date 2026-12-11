// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/_scratch_adorn /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// NOT BYTE-EXACT: measured 1400 B vs target 1401 B; instruction stream identical except stack-frame layout (locals: MeshPtr mesh at ebp+0x1c and this-save at ebp+0x28 in the target; here str temp 0x1c, mesh 0x38, this 0x44), i.e. 29 differing lines of operand offsets / frame size.
// 2008-06 native RBX::AdornRbxGfx::AdornRbxGfx(Ogre::VisualEngine*) 00674210 (1401 B), inactive recovery.
// Strings from the exe: "a3dr%d" 0084d4f8, "opt" 0084d4f4, "rbxdummymesh" 0084d4e4, "loff%d" 0084d4dc, "General" 008163c4,
// "Fonts\comics.fnt" 0084d500 (same font path as Fonts::getFont 00678310).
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
    // 00962da8: defined in AdornRbxGfx3.cpp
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
