// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// RBX::AdornRbxGfx viewport size / 2D text members as compiled into the June 2008 client (inactive native recovery).
// Same original unit as AdornRbxGfx.cpp (image block 0066f900..006743eb). Declarations: RbxGraphics/AdornRbxGfx2008.h.
#include "RbxGraphics/AdornRbxGfx2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include "OgreRbx/VRbxFont2008.h"
#include <OgreViewport.h>

namespace RBX
{
    // 00962da8: the 2D text font, an Ogre::SharedPtr<RbxFont> (vptr 0084d1d4, pRep at 00962dac) assigned from
    // RbxFont::fromFile by the AdornRbxGfx constructor 00674210 (guard `[00962dac] == 0`, call 00670670 on 00962da8).
    // INFERRED: the global is defined here (dynamic init constructs the empty SharedPtr: vptr + null pRep, the state the
    // constructor's `[00962dac] == 0` guard tests); declared extern only, nothing constructed it and exact code
    // assigned into a null-vptr object.
    // 00962da8: font2d (SharedPtr vptr; pRep 00962dac, pUseCount 00962db0)
    Ogre::SharedPtr<Ogre::RbxFont> font2d;

    // 0066f900 (slot 5): tail-jumps to Viewport::getActualWidth (rgmain import).
    int AdornRbxGfx::getWidth() const
    {
        return visualEngine->viewport->getActualWidth();
    }

    // 0066f910 (slot 6)
    int AdornRbxGfx::getHeight() const
    {
        return visualEngine->viewport->getActualHeight();
    }

    // 0066fda0 (slot 13): RbxFont::draw2D 00684730 with the y position flipped against the viewport height; the
    // result is written back as (x, y) of the returned Vector2.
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
#include <OgreParticleEmitter.h>
#include <math.h>

namespace RBX
{
    // 00673a90 (slot 0). NEAR MISS: 1613 B like the target, identical instruction stream; only the stack spill slot
    // numbering (esp+0x10/0x14/0x1c vs the target's 0x14/0x10) and frame size (0x14 vs 0x18) differ. The
    // explosion / sparkle nodes hold ParticleSystems (getAttachedObject(0) at -0x20, destroyParticleSystem slot
    // 0x134, removeAndDestroyChild slot 0x170). Tried: single-expression sm loads, sm locals per call, sm
    // local per if-block; none reproduced the extra temp.
    // 2026-11-29: one `sm` local hoisted to the top gives 99.88% (only the explosion loop's spill slot,
    // esp+0x10 vs 0x14, still differs); a loop-local sm there, sm after root, or a hoisted i change nothing.
    AdornRbxGfx::~AdornRbxGfx()
    {
        Ogre::SceneManager* sm;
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
            sm = visualEngine->sceneManager;
            sm->destroyParticleSystem(e->getName());
            sm = visualEngine->sceneManager;
            sm->destroySceneNode(explosionNodes[i]->getName());
        }
        if (explosionRoot)
        {
            sm = visualEngine->sceneManager;
            sm->destroySceneNode(explosionRoot->getName());
        }
        for (int i = 0; i < (int)sparkleNodes.size(); ++i)
        {
            Ogre::ParticleSystem* e = static_cast<Ogre::ParticleSystem*>(sparkleNodes[i]->getAttachedObject(0));
            sm = visualEngine->sceneManager;
            sm->destroyParticleSystem(e->getName());
            sm = visualEngine->sceneManager;
            sm->destroySceneNode(sparkleNodes[i]->getName());
        }
        if (sparkleRoot)
        {
            sm = visualEngine->sceneManager;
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
    // 00670210 (vtable slot 8, ret 8 = hidden Rect2D + TextureProxyBaseRef by value): resolve (TextureProxyBase slot 6,
    // the visual engine pointer passed as in setTexture 006700e0) with its RCP discarded, then
    // TextureManager::getSingleton().getByName(filename +0x0c) (ResourceManager vtable +0x4c) into a TexturePtr;
    // getHeight (+0x64) is read before getWidth (+0x60) (right-to-left arguments), both size_t (unsigned fild fix-up).
    G3D::Rect2D AdornRbxGfx::getTextureSize(TextureProxyBaseRef _texture) const
    {
        _texture->resolve(reinterpret_cast<G3D::RenderDevice*>(visualEngine));
        Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().getByName(_texture->filename);
        size_t width = texture->getWidth();
        size_t height = texture->getHeight();
        return G3D::Rect2D(G3D::Vector2(width, height));
    }

    // 00670d50 (vtable slot 2): the particle budget from the video memory (Ogre::getVideoMemory 00678510: 5000 under
    // 60,000,000 bytes, 12000 over 300,000,000, else 10000), particleCount (+0x44) = the quotas of every explosion
    // (+0xb8) and sparkle (+0xf4) system (the node's attached object 0, ParticleSystem at -0x20). Over budget, every
    // explosion's quota is scaled and its emitter 0 slowed by scale^(1/3) (0084d230, a float 1/3 widened) with
    // duration + (scale - 1) * 0.4 (00827494 1.0f, 00832a18 0.4f); every sparkle keeps one particle. ParticleEmitter
    // slots from the Ogre 1.4.5 class layout: +0x48/+0x4c set{Min,Max}ParticleVelocity, +0x54/+0x58 get..., +0xbc
    // getDuration, +0xc0/+0xc4 set{Min,Max}Duration.
    // NEAR MISS 96.8%: same 903 bytes and frame; maxParticles / the iterators sit 4 / 8 bytes lower than the target's
    // (esp+0x14 vs 0x18, 0x30 vs 0x38). Tried: one shared iterator (frame 0x28, 95.1%), iterator vs const_iterator,
    // quota or all loop locals declared first.
    void AdornRbxGfx::prepareRenderPass()
    {
        DWORD videoMemory = Ogre::getVideoMemory();
        int maxParticles = 10000;
        if (videoMemory < 60000000)
            maxParticles = 5000;
        else if (videoMemory > 300000000)
            maxParticles = 12000;

        particleCount = 0;
        for (std::map<std::string, Ogre::SceneNode*>::const_iterator it = explosions.begin(); it != explosions.end(); ++it)
            particleCount += static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0))->getParticleQuota();
        for (std::map<std::string, Ogre::SceneNode*>::const_iterator it = sparkles.begin(); it != sparkles.end(); ++it)
            particleCount += static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0))->getParticleQuota();

        if (particleCount > maxParticles)
        {
            float scale = (float)maxParticles / particleCount;
            for (std::map<std::string, Ogre::SceneNode*>::const_iterator it = explosions.begin(); it != explosions.end(); ++it)
            {
                Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0));
                Ogre::ParticleEmitter* emitter = system->getEmitter(0);
                int quota = system->getParticleQuota();
                float minVelocity = emitter->getMinParticleVelocity();
                float maxVelocity = emitter->getMaxParticleVelocity();
                float duration = emitter->getDuration();
                system->setParticleQuota((size_t)(quota * scale));
                float velocityScale = pow(scale, 1.0f / 3.0f);
                emitter->setMinParticleVelocity(velocityScale * minVelocity);
                emitter->setMaxParticleVelocity(velocityScale * maxVelocity);
                duration = (scale - 1.0f) * 0.4f + duration;
                emitter->setMinDuration(duration);
                emitter->setMaxDuration(duration);
            }
            for (std::map<std::string, Ogre::SceneNode*>::const_iterator it = sparkles.begin(); it != sparkles.end(); ++it)
            {
                Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject(0));
                system->getEmitter(0);
                system->setParticleQuota(1);
            }
            particleCount = maxParticles;
        }
    }

    // 00671f00 (ret 0xc, called by the 3D primitives): per submesh of MESH a pooled sub-entity (allocateSubEntity
    // 00671d60) gets the submesh (004208f0), the transform (Matrix4 +0xf0, rep movsd) and the material (setMaterial
    // 006850a0), and joins the RbxEntity (+0x98, func_0067da50). getNumSubMeshes is re-read every iteration.
    void AdornRbxGfx::addMesh(const Ogre::MeshPtr& mesh, const Ogre::Matrix4& transform, const Ogre::MaterialPtr& material)
    {
        for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
        {
            Ogre::RbxSubEntity* subEntity = allocateSubEntity();
            subEntity->setSubMesh(mesh->getSubMesh(i));
            subEntity->mTransform = transform;
            subEntity->setMaterial(material);
            entity->func_0067da50(subEntity);
        }
    }

    // 006700e0 (vtable slot 7, ret 8 = int + TextureProxyBaseRef by value): the 2D texture name (+0x08) becomes ""
    // for a null proxy, else the proxy's filename (+0x0c), and the proxy is resolved against the visual engine
    // (TextureProxyBase slot 6, its RCP result discarded) as in getTextureSize 00670210. `id` is unused.
    void AdornRbxGfx::setTexture(int id, TextureProxyBaseRef _texture)
    {
        if (_texture.isNull())
        {
            texture2d = "";
            return;
        }
        texture2d = _texture->filename;
        _texture->resolve(reinterpret_cast<G3D::RenderDevice*>(visualEngine));
    }
}

#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <stdio.h>

namespace RBX
{
    // 00670400 (thiscall, ret 8; callers cylinderAlongX 006726a0, sphere 00672ba0, quad 00672f50, ray 006735a0).
    // INFERRED: name and the int parameter's meaning (registry placeholder func_00670400; the openrbx 2007 analog
    // AppDraw/AdornRbxGfx.cpp calls it FUN_0066aae0). Body: _snprintf format 0084d214 (64-byte buffer), MaterialManager
    // getByName (vtable +0x4c) into textureMaterial +0x24, create (vtable +0x10, group "General" 008163c4) when null, then pass 0
    // of technique 0: setAmbient / setDiffuse / setSpecular / setShininess (0x827490) and setLightingEnabled(true).
    void AdornRbxGfx::setColorMaterial(const G3D::Color4& color, int variant)
    {
        char name[64];
        _snprintf(name, sizeof(name), "adrnClr%.3f%.3f%.3f%.3f%d", color.r, color.g, color.b, color.a, variant);
        textureMaterial = Ogre::MaterialManager::getSingleton().getByName(name);
        if (textureMaterial.isNull())
        {
            textureMaterial = Ogre::MaterialManager::getSingleton().create(name, "General");
            Ogre::Pass* pass = textureMaterial->getTechnique(0)->getPass(0);
            pass->setAmbient(color.r, color.g, color.b);
            pass->setDiffuse(color.r, color.g, color.b, color.a);
            pass->setSpecular(color.r, color.g, color.b, color.a);
            pass->setShininess(10.0f);
            textureMaterial->setLightingEnabled(true);
        }
    }
}

#include <OgreManualObject.h>
#include <OgreMesh.h>
#include <OgreSubMesh.h>
#include <OgreStringConverter.h>
#include <OgreResourceGroupManager.h>
#include <OgreSphere.h>
#include "OgreRbx/RbxAdornState2008.h"

namespace RBX
{
    void AdornRbxGfx::sphere(const G3D::Sphere& sphere, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
    {
        Ogre::RbxAdornState state;
        setColorMaterial(solidColor * 0.8f, 0);
        std::string name("sph0001");
        Ogre::MeshPtr mesh = getMesh(name);
        if (mesh.isNull())
        {
            Ogre::ManualObject* object = state.sphere(visualEngine->sceneManager, "sph" + uniqueName(), NULL, 1.0f, 17, 17);
            for (int i = 0; i < (int)object->getNumSections(); ++i)
                object->setMaterialName(i, textureMaterial->getName());
            mesh = object->convertToMesh(visualEngine->sceneManager->getName() + "smsh" + Ogre::StringConverter::toString(meshes.size()),
                                         Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
            meshes[name] = mesh;
            Ogre::Sphere bounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
            for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
                renderNode->setSphere(mesh->getSubMesh(i), bounds);
        }
        Ogre::Matrix4 transform;
        getObjectToWorld(transform, Ogre::Vector3(sphere.center.x, sphere.center.y, sphere.center.z),
                         Ogre::Vector3(sphere.radius, sphere.radius, sphere.radius), Ogre::Quaternion(1, 0, 0, 0));
        addMesh(mesh, transform, textureMaterial);
    }    // 00672ba0 (vtable slot 17): one cached unit-sphere mesh "sph0001" (meshes +0x78; getMesh 006712e0), built on first
    // use by RbxAdornState::sphere 006892d0 (radius 1, 17 slices, 17 stacks) as ManualObject "sph" + uniqueName, every
    // section on the colour material (+0x24, setColorMaterial 00670400 with solidColor * 0.8f 00819b48), converted to
    // mesh sceneManager name + "smsh" + meshes.size() in the default resource group, cached, and its bounding sphere
    // registered per submesh on renderNode (+0x34, RbxSceneNode::setSphere slot 113). Then scaled by the radius at
    // the centre (getObjectToWorld 0066faf0, identity rotation) into sub-entities (addMesh 00671f00).
    // DRAFT 72.5%: same calls in the same order, frame 0x14c vs the target's 0x144 (8 bytes more temporaries shift
    // every stack offset). Tried: named radius local, named rotation/scale/offset locals, MeshPtr assigned after
    // declaration, setColorMaterial before the RbxAdornState (80.5% but reorders the constructor call: wrong).

}
