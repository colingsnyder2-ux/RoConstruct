// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 2008-06 native Ogre::RbxEntity::removeSubEntity 0067d2d0 (241 B, ret 4): find the sub entity in mSubEntityList (+0xd8),
// erase it when present and delete it either way (virtual deleting destructor). Called by AggregateChunk's destructor 004e81d0.
#undef OGRE_NONCLIENT_BUILD
#include "OgreRbx/RbxEntity2008.h"
#include "AppUnit67C_2008/RbxSubEntity2008.h"
#include <algorithm>
namespace Ogre {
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
