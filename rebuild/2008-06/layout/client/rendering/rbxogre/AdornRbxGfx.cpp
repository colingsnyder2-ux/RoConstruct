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

// INFERRED: callee returns a 2-float vector through a local buffer (first arg); args are (out, int, double, int).
extern "C" void* g_00962dac;
extern "C" int __fastcall fn_00684640(void* self, int unusedEdx, float* out, int a2, double a3, int a5);

extern "C" void __stdcall fn_0066fe30(float* result, int a2, double a3, int a5)
{
    float v[2];
    fn_00684640(g_00962dac, 0, v, a2, a3, a5);
    result[0] = v[0];
    result[1] = v[1];
}
