// STOPGAP: Ogre::ParticleSystem::CmdRenderer::doSet (00541d70) from ogre-1.4.5 source, rbxgs build flags; not verified exact
// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{libs}/ogre/OgreMain/include
#include "OgrePrerequisites.h"
#include "OgreParticleSystem.h"
namespace Ogre {
    void ParticleSystem::CmdRenderer::doSet(void* target, const String& val)
    {
        static_cast<ParticleSystem*>(target)->setRenderer(val);
    }
}
