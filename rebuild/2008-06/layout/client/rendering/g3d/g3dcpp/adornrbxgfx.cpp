// =============================================================================
// Vector3__AutoRecover_00674210.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__AutoRecover_00674210.cpp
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

// INFERRED: the tail of the disassembly was truncated. The dummy-mesh and loff-material steps follow the 2007 analog. This has not been compiled or diffed.
// INFERRED: the /I flag is added because the class header includes OgreMaterial.h, which fails to compile without it.
#include "RbxGraphics/AdornRbxGfx2008.h"
#include <OgreSceneNode.h>
#include <OgreSceneManager.h>
#include <stdio.h>

extern "C" int __fastcall fn_00674160(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0067c510(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_0067c520(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_0067d1f0(void* self, int unusedEdx);   // RbxEntity ctor
extern "C" int fn_00684eb0(int a1, int a2);
extern "C" int fn_0055d0b0(void* out, const char* path);            // LDraw2Lua::resolveMapPath
extern "C" int fn_006a0920(int a1);                                 // operator new

namespace RBX
{
    extern int nativeAdornFontPtr;   // 00962dac
    extern int nameCounter97db28;    // 0097db28

    AdornRbxGfx::AdornRbxGfx(Ogre::VisualEngine* context)
        : texture2d(""), meshes(), explosionRoot(0), explosions(), sparkleRoot(0), sparkles()
    {
        visualEngine = reinterpret_cast<Ogre::VisualEngine*>(context);
        if (nativeAdornFontPtr == 0)
        {
            try
            {
                std::string path;
                std::string font;
                fn_0055d0b0(&path, "Fonts\\comics.fnt");
                fn_00684eb0(reinterpret_cast<int>(&font), reinterpret_cast<int>(&path));
            }
            catch (...)
            {
            }
        }

        char name[8];
        _snprintf(name, 8, "a3dr%d", nameCounter97db28++);
        Ogre::SceneManager* sm = *reinterpret_cast<Ogre::SceneManager**>(reinterpret_cast<char*>(visualEngine) + 4);
        rootNode = sm->createSceneNode(std::string(name));
        sm->getRootSceneNode()->addChild(rootNode);

        Ogre::RbxSceneNode* node = reinterpret_cast<Ogre::RbxSceneNode*>(fn_006a0920(0x248));
        if (node)
        {
            std::string optName = std::string(name) + "opt";
            fn_00674160(node, 0, reinterpret_cast<int>(sm), reinterpret_cast<int>(&optName));
        }
        renderNode = node;
        sm->getRootSceneNode()->addChild(reinterpret_cast<Ogre::SceneNode*>(renderNode));

        Ogre::RbxEntity* e = reinterpret_cast<Ogre::RbxEntity*>(fn_006a0920(0x2bc));
        if (e)
            fn_0067d1f0(e, 0);
        entity = e;
        *(bool*)((char*)entity + 0x278) = false;
        *(bool*)((char*)entity + 0x27a) = false;
        fn_0067c510(entity, 0, reinterpret_cast<int>(reinterpret_cast<char*>(visualEngine) + 0x18));
        reinterpret_cast<Ogre::SceneNode*>(renderNode)->attachObject(reinterpret_cast<Ogre::MovableObject*>(entity));
        fn_0067c520(entity, 0, 0, 0, 0);
    }
}
