// =============================================================================
// AutoRecover_00690460.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00690460.cpp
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

#include <algorithm>

namespace Ogre
{

// INFERRED: minimal layout of Ogre::Light (vtable slot 1 = getCastShadows, float at +0xC8)
class Light {
public:
    // INFERRED: slot 0 is the virtual destructor (placeholder so getCastShadows lands in slot 1)
    virtual ~Light();
    virtual bool getCastShadows() const;
    char pad[0xC4];
    float tempSquareDist;
};

class SceneManager {
public:
    struct lightsForShadowTextureLess {
        bool operator()(const Light* l1, const Light* l2) const
        {
            if (l1 == l2)
                return false;

            // sort shadow casters first
            if (l1->getCastShadows() != l2->getCastShadows())
                return l1->getCastShadows();

            // otherwise sort by distance (nearest first)
            // INFERRED: operand order written to match fld l2 / fcomp l1
            return l2->tempSquareDist > l1->tempSquareDist;
        }
    };
};

} // namespace Ogre

// Explicit instantiation of the vendor STL helper from <algorithm>
template void std::_Insertion_sort1<Ogre::Light**, Ogre::SceneManager::lightsForShadowTextureLess, Ogre::Light*>(
    Ogre::Light**, Ogre::Light**, Ogre::SceneManager::lightsForShadowTextureLess, Ogre::Light**);
