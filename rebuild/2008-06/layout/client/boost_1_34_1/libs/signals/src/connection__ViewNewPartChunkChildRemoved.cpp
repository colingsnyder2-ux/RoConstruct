// =============================================================================
// connection__ViewNewPartChunkChildRemoved.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/boost_1_34_1/libs/signals/src/connection__ViewNewPartChunkChildRemoved.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include "ViewNew/PartChunk.h"
#include "v8datamodel/SpecialShape.h"

namespace RBX { namespace ViewNew {
void PartChunk::onChildRemoved(boost::shared_ptr<Instance> child)
{
    if (child.get() == specialShape) {
        shapePropertyChangedConnection.disconnect();
        specialShape = NULL;
        invalidateMesh();
    }
}
} }
