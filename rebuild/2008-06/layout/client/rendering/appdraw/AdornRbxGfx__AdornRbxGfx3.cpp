// =============================================================================
// AdornRbxGfx__AdornRbxGfx3.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/appdraw/AdornRbxGfx__AdornRbxGfx3.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "RbxGraphics/AdornRbxGfx2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include "OgreRbx/VRbxFont2008.h"
#include <OgreViewport.h>

namespace RBX
{
    // INFERRED: the global is defined here (dynamic init constructs the empty SharedPtr: vptr + null pRep, the state the
    Ogre::SharedPtr<Ogre::RbxFont> font2d;

    int AdornRbxGfx::getWidth() const
    {
        return visualEngine->viewport->getActualWidth();
    }

    int AdornRbxGfx::getHeight() const
    {
        return visualEngine->viewport->getActualHeight();
    }

    G3D::Vector2 AdornRbxGfx::drawFont2D(const std::string& s, const G3D::Vector2& pos2d, double size,
                                         const G3D::Color4& color, const G3D::Color4& outline, XAlign xalign,
                                         YAlign yalign, Spacing spacing) const
    {
        G3D::Vector2 pos(pos2d.x, (getHeight() - 1) - pos2d.y);
        G3D::Vector2 bounds = font2d->draw2D(visualEngine, s, pos, size, color, outline,
                                             (Ogre::RbxFont::XAlign)xalign, (Ogre::RbxFont::YAlign)yalign,
                                             (Ogre::RbxFont::Spacing)spacing);
        return G3D::Vector2(bounds.x, bounds.y);
    }
}

#include "OgreRbxNode/RbxSceneNode2008.h"
#include "OgreRbx/RbxEntity2008.h"
#include "AppUnit67C_2008/RbxSubEntity2008.h"
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreParticleSystem.h>

namespace RBX
{
    AdornRbxGfx::~AdornRbxGfx()
    {
        meshes.clear();
        Ogre::SceneNode* root = visualEngine->sceneManager->getRootSceneNode();
        root->removeAndDestroyChild(rootNode->getName());
        visualEngine->sceneManager->getRootSceneNode()->removeChild(renderNode);
        delete renderNode;
        delete entity;
        for (int i = 0; i < (int)freeSubEntities.size(); ++i)
            delete freeSubEntities[i];
        for (int i = 0; i < (int)usedSubEntities.size(); ++i)
            delete usedSubEntities[i];
        for (int i = 0; i < (int)explosionNodes.size(); ++i)
        {
            Ogre::ParticleSystem* e = static_cast<Ogre::ParticleSystem*>(explosionNodes[i]->getAttachedObject(0));
            Ogre::SceneManager* sm = visualEngine->sceneManager;
            sm->destroyParticleSystem(e->getName());
            sm = visualEngine->sceneManager;
            sm->destroySceneNode(explosionNodes[i]->getName());
        }
        if (explosionRoot)
        {
            Ogre::SceneManager* sm = visualEngine->sceneManager;
            sm->destroySceneNode(explosionRoot->getName());
        }
        for (int i = 0; i < (int)sparkleNodes.size(); ++i)
        {
            Ogre::ParticleSystem* e = static_cast<Ogre::ParticleSystem*>(sparkleNodes[i]->getAttachedObject(0));
            Ogre::SceneManager* sm = visualEngine->sceneManager;
            sm->destroyParticleSystem(e->getName());
            sm = visualEngine->sceneManager;
            sm->destroySceneNode(sparkleNodes[i]->getName());
        }
        if (sparkleRoot)
        {
            Ogre::SceneManager* sm = visualEngine->sceneManager;
            sm->destroySceneNode(sparkleRoot->getName());
        }
        explosionNodes.clear();
        explosions.clear();
        sparkleNodes.clear();
        sparkles.clear();
    }
}

#include <GLG3D/Texture.h>
#include <OgreTextureManager.h>
#include <OgreTexture.h>

namespace RBX
{
    G3D::Rect2D AdornRbxGfx::getTextureSize(TextureProxyBaseRef _texture) const
    {
        _texture->resolve(reinterpret_cast<G3D::RenderDevice*>(visualEngine));
        Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().getByName(_texture->filename);
        size_t width = texture->getWidth();
        size_t height = texture->getHeight();
        return G3D::Rect2D(G3D::Vector2(width, height));
    }
}

#ifdef ADORNRBXGFX_HEADER_DECLARES_SET_COLOR_MATERIAL
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <stdio.h>

namespace RBX
{
    // INFERRED: name and the int parameter's meaning (registry placeholder func_00670400; the openrbx 2007 analog
    void AdornRbxGfx::setColorMaterial(const G3D::Color4& color, int variant)
    {
        char name[64];
        _snprintf(name, sizeof(name), "setColor%.3f%.3f%.3f%.3f%d", color.r, color.g, color.b, color.a, variant);
        textureMaterial = Ogre::MaterialManager::getSingleton().getByName(name);
        if (textureMaterial.isNull())
        {
            textureMaterial = Ogre::MaterialManager::getSingleton().create(name, "adorn3d");
            Ogre::Pass* pass = textureMaterial->getTechnique(0)->getPass(0);
            pass->setAmbient(color.r, color.g, color.b);
            pass->setDiffuse(color.r, color.g, color.b, color.a);
            pass->setSpecular(color.r, color.g, color.b, color.a);
            pass->setShininess(10.0f);
            textureMaterial->setLightingEnabled(true);
        }
    }
}
#endif
