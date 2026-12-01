// =============================================================================
// Recovery_0066fe30_AdornRbxGfxRecovery_0066fe30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxgraphics/rbxgraphics/Recovery_0066fe30_AdornRbxGfxRecovery_0066fe30.cpp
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
