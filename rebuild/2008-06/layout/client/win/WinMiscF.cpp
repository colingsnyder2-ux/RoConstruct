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

// NEEDS-DECL: stand-in for the original element type E (sizeof == 320); std::bitset<2560> is used because no types may be defined here
#include <list>
#include <bitset>

typedef std::bitset<2560> E;

void use_list(std::list<E>& l, const E& e)
{
  l.push_back(e);
}

void make_list()
{
  std::list<E> l;
  E e;
  l.push_back(e);
}
