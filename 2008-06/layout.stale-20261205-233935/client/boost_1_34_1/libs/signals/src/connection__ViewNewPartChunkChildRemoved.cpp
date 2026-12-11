// =============================================================================
// connection__ViewNewPartChunkChildRemoved.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/boost_1_34_1/libs/signals/src/connection__ViewNewPartChunkChildRemoved.cpp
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
