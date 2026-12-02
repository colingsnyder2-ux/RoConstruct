// ATL::AtlThrowImpl: throws CMemoryException for E_OUTOFMEMORY, else COleException.
// Callee names come from the 2008 disassembly (AfxThrowMemoryException / AfxThrowOleException).

typedef long HRESULT;

void __stdcall AfxThrowMemoryException();
void __stdcall AfxThrowOleException(long sc);

namespace ATL {
void __stdcall AtlThrowImpl(long hr)
{
    if (hr == (long)0x8007000e) // E_OUTOFMEMORY
        AfxThrowMemoryException();
    AfxThrowOleException(hr);
}
}

// Collector and helper symbols follow the original identity registry.
#undef OGRE_NONCLIENT_BUILD
#include <OgreTextureManager.h>
#include <OgreLogManager.h>
#include <OgreStringConverter.h>

namespace Ogre {
void releaseUnusedResources(ResourceManager&, const String&, const StringVector&);
}
namespace PlayerNativeMaterial {
void collectUnusedTextures() {
    static int count = 0;
    if (++count % 32 == 0) {
        int before = Ogre::TextureManager::getSingleton().getMemoryUsage();
        Ogre::StringVector keep;
        keep.push_back("*\\content\\*");
        Ogre::releaseUnusedResources(Ogre::TextureManager::getSingleton(), "Texture", keep);
        int after = Ogre::TextureManager::getSingleton().getMemoryUsage();
        Ogre::LogManager::getSingleton().logMessage("Tex usage: "
            + Ogre::StringConverter::toString(before) + " => " + Ogre::StringConverter::toString(after));
    }
}
}
