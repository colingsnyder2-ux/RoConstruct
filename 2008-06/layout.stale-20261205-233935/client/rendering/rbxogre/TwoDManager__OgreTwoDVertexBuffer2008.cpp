// =============================================================================
// TwoDManager__OgreTwoDVertexBuffer2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/TwoDManager__OgreTwoDVertexBuffer2008.cpp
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
#include "OgreRbxNode/TwoDManager2008.h"
#include <OgreHardwareBufferManager.h>
#include <OgreVertexIndexData.h>
namespace Ogre
{
// INFERRED: method name from original target 006829a0 and TwoDManager::render caller.
void TwoDManager::createVertexBuffer(unsigned int count) {
 renderOp.vertexData = new VertexData;
 renderOp.vertexData->vertexStart = 0;
 VertexDeclaration* declaration = renderOp.vertexData->vertexDeclaration;
 size_t offset = 0;
 declaration->addElement(0, offset, VET_FLOAT3, VES_POSITION);
 offset += VertexElement::getTypeSize(VET_FLOAT3);
 declaration->addElement(0, offset, VET_COLOUR, VES_DIFFUSE);
 offset += VertexElement::getTypeSize(VET_COLOUR);
 declaration->addElement(0, offset, VET_FLOAT2, VES_TEXTURE_COORDINATES);
 vertexBuffer = HardwareBufferManager::getSingleton().createVertexBuffer(
     declaration->getVertexSize(0),
     count,
     HardwareBuffer::HBU_DYNAMIC_WRITE_ONLY_DISCARDABLE,
     false);
 renderOp.vertexData->vertexBufferBinding->setBinding(0, vertexBuffer);
 renderOp.useIndexes = false;
 renderOp.operationType = RenderOperation::OT_TRIANGLE_LIST;
}
}
