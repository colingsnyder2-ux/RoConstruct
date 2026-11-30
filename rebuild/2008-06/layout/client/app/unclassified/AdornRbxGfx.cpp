// RBX::AdornRbxGfx mesh-cache lookup as compiled into the June 2008 client (inactive native recovery).
// Same original unit as AdornRbxGfx.cpp (image block 0066f900..006743eb). Declarations: RbxGraphics/AdornRbxGfx2008.h.
#include "RbxGraphics/AdornRbxGfx2008.h"

// Declaration: RbxGraphics/AdornRbxGfx2008.h (private, after releaseSubEntities; added in batch 37, so the former
// ADORNRBXGFX_HEADER_DECLARES_GETMESH guard is gone). Measured in batch 35 against a scratch header: 006712e0 and its
// __ehhandler 007dc8e3 compile byte-identical.
namespace RBX
{
    // 006712e0 (thiscall, ret 0x20 = hidden MeshPtr return + std::string by value): called by box 00671fd0,
    // sphere 00672ba0 and ray 006735a0 right after they build a mesh name with _snprintf; meshes (+0x78)
    // find 006710e0, MeshPtr copy ctor (rgmain import) on node +0x28 (value of pair<const string, MeshPtr>) when
    // found, MeshPtr() otherwise, then ~basic_string on the by-value name. EH: __ehhandler 007dc8e3, unwind
    // funclets 007dc8c0 / 007dc8c9.
    // INFERRED: the method name (registry placeholder func_006712e0); the signature is from the call sites.
    // The declare-then-assign iterator (not copy-initialisation) is what reads the find result through eax
    // as the original does (copy-initialisation reads the RVO slot and is 194 bytes).
    Ogre::MeshPtr AdornRbxGfx::getMesh(std::string name)
    {
        std::map<std::string, Ogre::MeshPtr>::iterator it;
        it = meshes.find(name);
        if (it != meshes.end())
            return it->second;
        return Ogre::MeshPtr();
    }
}

#include <GLG3D/Texture.h>

void RBX::AdornRbxGfx::setTexture(int id, TextureProxyBaseRef texture)
{
    if (texture.isNull()) {
        texture2d = "";
        return;
    }
    texture2d = texture->filename;
    texture->resolve(reinterpret_cast<G3D::RenderDevice*>(visualEngine));
}

#include "OgreRbx/VisualEngine2008.h"
#include <OgreSceneNode.h>
#include <OgreParticleSystem.h>
#include <OgreParticleEmitter.h>
#include <cmath>

void RBX::AdornRbxGfx::prepareRenderPass()
{
    unsigned int value = Ogre::getVideoMemory();
    int limit = 10000;
    if (value < 60000000) limit = 5000;
    else if (value > 300000000) limit = 12000;
    particleCount = 0;
    std::map<std::string, Ogre::SceneNode*>::iterator it;
    for (it = explosions.begin(); it != explosions.end(); ++it) {
        Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject((unsigned short)0));
        particleCount += system->getParticleQuota();
    }
    for (it = sparkles.begin(); it != sparkles.end(); ++it) {
        Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject((unsigned short)0));
        particleCount += system->getParticleQuota();
    }
    int count = particleCount;
    if (count > limit) {
        float ratio = (float)limit / count;
        for (it = explosions.begin(); it != explosions.end(); ++it) {
            Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject((unsigned short)0));
            Ogre::ParticleEmitter* emitter = system->getEmitter(0);
            int quota = system->getParticleQuota();
            float minVelocity = emitter->getMinParticleVelocity();
            float maxVelocity = emitter->getMaxParticleVelocity();
            float duration = emitter->getDuration();
            system->setParticleQuota((unsigned int)(quota * ratio));
            float scale = (float)pow((double)ratio, 0.3333333432674408);
            emitter->setMinParticleVelocity(scale * minVelocity);
            emitter->setMaxParticleVelocity(scale * maxVelocity);
            float newDuration = duration + (ratio - 1.0f) * 0.4000000059604645f;
            emitter->setMinDuration(newDuration);
            emitter->setMaxDuration(newDuration);
        }
        for (it = sparkles.begin(); it != sparkles.end(); ++it) {
            Ogre::ParticleSystem* system = static_cast<Ogre::ParticleSystem*>(it->second->getAttachedObject((unsigned short)0));
            system->getEmitter(0);
            system->setParticleQuota(1);
        }
        particleCount = limit;
    }
}
