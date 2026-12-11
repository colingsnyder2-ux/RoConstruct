// =============================================================================
// AdornRbxGfx.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/appdraw/AdornRbxGfx.cpp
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
#include <OgreParticleEmitter.h>
#include <math.h>

namespace RBX
{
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
    G3D::Rect2D AdornRbxGfx::getTextureSize(TextureProxyBaseRef _texture) const
    {
        _texture->resolve(reinterpret_cast<G3D::RenderDevice*>(visualEngine));
        Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().getByName(_texture->filename);
        size_t width = texture->getWidth();
        size_t height = texture->getHeight();
        return G3D::Rect2D(G3D::Vector2(width, height));
    }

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
    // INFERRED: name and the int parameter's meaning (registry placeholder func_00670400; the openrbx 2007 analog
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
    }
}

// INFERRED: name attachRbxGfxAdorn (CRobloxView.h); member form of AutoRecover_0045b3a0.cpp (was extern "C" fn_0045b3a0).
#include "CRobloxView.h"
#include "v8datamodel/DataModel.h"
#include "RenderLib/ViewNew2008.h"

void CRobloxWnd::attachRbxGfxAdorn()
{
    RBX::ViewBase* view = new RBX::ViewNew::ViewRbxGfx(dataModelPtr);
    slot_b0.reset(view);   // INFERRED: slot_b0/slot_b4 are std::auto_ptr in CRobloxView.h; reset() is the compare/delete/store sequence

    RBX::AdornRbxGfx* adorn = new RBX::AdornRbxGfx(visualEngine);
    slot_b4.reset(adorn);
}

#include "OgreRbxNode/TwoDManager2008.h"

namespace RBX
{
    extern int nameCounter;

    void AdornRbxGfx::rect2d(const G3D::Rect2D& rect, const G3D::Color4& color) const
    {
        visualEngine->twoD->addQuad(texture2d, color,
                                    rect.x0(), (getHeight() - 1) - rect.y0(),
                                    rect.x1(), (getHeight() - 1) - rect.y1(),
                                    0, 0, 1, 1);
    }

    static inline void outlineRectangle2d(const AdornRbxGfx* adorn, Ogre::TwoDManager* twoD,
                                          float x0, float y0, float x1, float y1, const G3D::Color4& color)
    {
        twoD->primitive(Ogre::RenderOperation::OT_LINE_LIST,
                        x0, (adorn->getHeight() - 1) - y0,
                        x1, (adorn->getHeight() - 1) - y1,
                        color);
    }

    void AdornRbxGfx::outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color) const
    {
        outlineRectangle2d(this, visualEngine->twoD, rect.x0(), rect.y0(), rect.x1(), rect.y1(), color);
    }

    void AdornRbxGfx::line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, const G3D::Color4& color) const
    {
        Ogre::TwoDManager* twoD = visualEngine->twoD;
        twoD->outlineRectangle(p0.x, (getHeight() - 1) - p0.y,
                               p1.x, (getHeight() - 1) - p1.y,
                               color);
    }

    G3D::Rect2D AdornRbxGfx::getViewport() const
    {
        Ogre::Viewport* viewport = visualEngine->viewport;
        return G3D::Rect2D::xywh(viewport->getActualLeft(), viewport->getActualTop(),
                                 viewport->getActualWidth(), viewport->getActualHeight());
    }

    void AdornRbxGfx::finishRenderPass()
    {
        rootNode->removeAndDestroyAllChildren();
        visualEngine->sceneManager->destroyAllManualObjects();
        nameCounter = 0;
        entity->func_0067d3d0();
        releaseSubEntities();
    }
}

// INFERRED differences from the exe: the donor's frustum culling (isVisible / distance) is omitted; the meshes are cached in
#include <OgreQuaternion.h>
#include <OgreMatrix4.h>

namespace RBX
{
    namespace
    {
        void registerBounds(Ogre::MeshPtr& mesh, Ogre::RbxSceneNode* node)
        {
            Ogre::Sphere bounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
            for (int i = 0; i < (int)mesh->getNumSubMeshes(); ++i)
                node->setSphere(mesh->getSubMesh(i), bounds);
        }
    }

    void AdornRbxGfx::box(const G3D::AABox& box, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
    {
        setColorMaterial(solidColor * 0.8f, 1);
        std::string name("box0001");
        Ogre::MeshPtr mesh = getMesh(name);
        if (mesh.isNull())
        {
            Ogre::ManualObject* object = visualEngine->sceneManager->createManualObject("box" + uniqueName());
            object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
            static const float normals[6][3] = { {1,0,0}, {-1,0,0}, {0,1,0}, {0,-1,0}, {0,0,1}, {0,0,-1} };
            int index = 0;
            for (int face = 0; face < 6; ++face)
            {
                Ogre::Vector3 n(normals[face][0], normals[face][1], normals[face][2]);
                Ogre::Vector3 u = (face < 2) ? Ogre::Vector3(0, 1, 0) : (face < 4) ? Ogre::Vector3(0, 0, 1) : Ogre::Vector3(1, 0, 0);
                Ogre::Vector3 v = n.crossProduct(u);
                Ogre::Vector3 c[4] = { n - u - v, n + u - v, n + u + v, n - u + v };
                static const int tri[6] = { 0, 1, 2, 0, 2, 3 };
                for (int t = 0; t < 6; ++t)
                {
                    object->position(c[tri[t]]);
                    object->normal(n);
                    object->index(index++);
                }
            }
            object->end();
            object->setMaterialName(0, textureMaterial->getName());
            mesh = object->convertToMesh(visualEngine->sceneManager->getName() + "bmsh" + Ogre::StringConverter::toString(meshes.size()),
                                         Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
            meshes[name] = mesh;
            registerBounds(mesh, renderNode);
        }
        G3D::Vector3 center = box.center();
        G3D::Vector3 half = (box.high() - box.low()) * 0.5f;
        Ogre::Matrix4 transform;
        getObjectToWorld(transform, Ogre::Vector3(center.x, center.y, center.z), Ogre::Vector3(half.x, half.y, half.z),
                         Ogre::Quaternion(1, 0, 0, 0));
        addMesh(mesh, transform, textureMaterial);
    }

    void AdornRbxGfx::cylinderAlongX(float radius, float length, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
    {
        setColorMaterial(solidColor, 0);
        std::string name("cyl0001");
        Ogre::MeshPtr mesh = getMesh(name);
        if (mesh.isNull())
        {
            Ogre::RbxAdornState state;
            Ogre::SceneManager* manager = visualEngine->sceneManager;
            Ogre::ManualObject* object = state.cylinder(manager, "cyl" + uniqueName(), NULL, 1.0f, 1.0f, 1.0f, 12, 1);
            for (int i = 0; i < (int)object->getNumSections(); ++i)
                object->setMaterialName(i, textureMaterial->getName());
            mesh = object->convertToMesh(manager->getName() + "cmsh" + Ogre::StringConverter::toString(meshes.size()),
                                         Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
            meshes[name] = mesh;
            registerBounds(mesh, renderNode);
        }
        Ogre::Matrix4 world;
        getObjectToWorld(world);
        Ogre::Matrix4 local;
        local.makeTransform(Ogre::Vector3(-length * 0.5f, 0, 0), Ogre::Vector3(radius, radius, length),
                            Ogre::Quaternion(Ogre::Degree(90.0f), Ogre::Vector3(0, 1, 0)));
        addMesh(mesh, world.concatenate(local), textureMaterial);
    }

    void AdornRbxGfx::quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2,
                           const G3D::Vector3& v3, const G3D::Color4& color)
    {
        setColorMaterial(color, 0);
        std::string name("quad0001");
        Ogre::MeshPtr mesh = getMesh(name);
        if (mesh.isNull())
        {
            Ogre::ManualObject* object = visualEngine->sceneManager->createManualObject("ln" + uniqueName());
            object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
            static const float pos[6][2] = { {0.5f, 0.5f}, {-0.5f, 0.5f}, {-0.5f, -0.5f}, {0.5f, 0.5f}, {-0.5f, -0.5f}, {0.5f, -0.5f} };
            for (int i = 0; i < 6; ++i)
            {
                object->position(0.0f, pos[i][0], pos[i][1]);
                object->normal(1.0f, 0.0f, 0.0f);
                object->index(i);
            }
            object->end();
            object->setMaterialName(0, textureMaterial->getName());
            mesh = object->convertToMesh(visualEngine->sceneManager->getName() + "qmsh" + Ogre::StringConverter::toString(meshes.size()),
                                         Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
            meshes[name] = mesh;
            registerBounds(mesh, renderNode);
        }
        G3D::Vector3 center(v0.x, (v0.y + v1.y + v2.y + v3.y) * 0.25f, (v0.z + v1.z + v2.z + v3.z) * 0.25f);
        Ogre::Matrix4 transform;
        getObjectToWorld(transform);
        Ogre::Matrix4 local;
        local.makeTransform(Ogre::Vector3(center.x, center.y, center.z), Ogre::Vector3(1.0f, v2.y - v0.y, v2.z - v0.z),
                            Ogre::Quaternion(1, 0, 0, 0));
        addMesh(mesh, transform.concatenate(local), textureMaterial);
    }

    void AdornRbxGfx::ray(const G3D::Ray& ray, const G3D::Color4& color, float scale)
    {
        setColorMaterial(color, 0);
        std::string name("ray0001");
        Ogre::MeshPtr mesh = getMesh(name);
        if (mesh.isNull())
        {
            Ogre::RbxAdornState state;
            Ogre::SceneManager* manager = visualEngine->sceneManager;
            Ogre::ManualObject* object = state.cylinder(manager, "ray" + uniqueName(), NULL, 0.05f, 0.05f, 1.0f, 12, 1);
            for (int i = 0; i < (int)object->getNumSections(); ++i)
                object->setMaterialName(i, textureMaterial->getName());
            mesh = object->convertToMesh(manager->getName() + "amsh" + Ogre::StringConverter::toString(meshes.size()),
                                         Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
            meshes[name] = mesh;
            registerBounds(mesh, renderNode);
        }
        float length = ray.direction.magnitude() / 1.3f;
        Ogre::Quaternion rotation = Ogre::Vector3(0, 0, 1).getRotationTo(Ogre::Vector3(ray.direction.x, ray.direction.y, ray.direction.z));
        Ogre::Matrix4 transform;
        getObjectToWorld(transform, Ogre::Vector3(ray.origin.x, ray.origin.y, ray.origin.z),
                         Ogre::Vector3(length * 0.5f, length * 0.5f, length), rotation);
        addMesh(mesh, transform, textureMaterial);
    }
}

#include <new>

namespace RBX
{
    class AdornRbxGfx;
}

// INFERRED: no header for AdornRbxGfx was provided, so the destructor body at 0x00673a90
extern "C" void __fastcall fn_00673a90(RBX::AdornRbxGfx* self, int unusedEdx);

// INFERRED: this is the compiler-generated scalar deleting destructor of RBX::AdornRbxGfx,
// so it is written as a plain function with the flags dword (bit 0 = also delete).
extern "C" RBX::AdornRbxGfx* __fastcall fn_006741f0(RBX::AdornRbxGfx* self, int unusedEdx, unsigned int flags)
{
    fn_00673a90(self, 0);
    if (flags & 1) {
        ::operator delete((void*)self);
    }
    return self;
}
