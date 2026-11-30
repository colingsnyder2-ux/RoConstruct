// =============================================================================
// OgreRbxEntityRemoveSubEntity2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/OgreRbxEntityRemoveSubEntity2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#undef OGRE_NONCLIENT_BUILD
#include "OgreRbx/RbxEntity2008.h"
#include "AppUnit67C_2008/RbxSubEntity2008.h"
#include <algorithm>
namespace Ogre
{
void RbxEntity::removeSubEntity(RbxSubEntity* subEntity)
{
    for (SubEntityList::iterator it = mSubEntityList.begin(); it != mSubEntityList.end(); ++it) {
        if (*it == subEntity) {
            mSubEntityList.erase(it);
            break;
        }
    }
    delete subEntity;
}
}
