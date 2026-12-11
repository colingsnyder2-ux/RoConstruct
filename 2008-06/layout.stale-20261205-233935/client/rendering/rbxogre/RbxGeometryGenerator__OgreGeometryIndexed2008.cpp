// =============================================================================
// RbxGeometryGenerator__OgreGeometryIndexed2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/RbxGeometryGenerator__OgreGeometryIndexed2008.cpp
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
#include <OgrePrerequisites.h>
#include <OgreVector3.h>
// INFERRED: 0067c130 inlines box construction but imports Vector3::length (unlike 0067bcc0).
#pragma push_macro("inline")
#define inline __forceinline
#include <OgreAxisAlignedBox.h>
#pragma pop_macro("inline")
#include "OgreRbx/GeometryCreate2008.h"
#include "OgreRbx/RbxSubMesh2008.h"
#include <OgreHardwareBufferManager.h>
#include <OgreLogManager.h>
#include <OgreStringConverter.h>

namespace Ogre
{
// INFERRED: method/signature from 0067c130 analog; fields from original allocation and stores.
RbxSubMesh* GeometryBuilder::createIndexed(const float*vertices,unsigned vertexCount,const float*normals,const float*colours,const float*texCoords,const unsigned short*indices16,const unsigned*indices32,unsigned triangleCount,Vector3*minimum,Vector3*maximum){
 boost::call_once(initializeGeometryContext,geometryOnce);
 GeometryContext*context=geometryContext;
 boost::recursive_mutex::scoped_lock lock(context->mutex);
 RbxSubMesh*result=new RbxSubMesh;
 result->parent=0;
 result->vertexData=createVertexData(vertices,vertexCount,normals,colours,texCoords);
 result->useSharedVertices=false;
 unsigned indexCount=3*triangleCount;
 HardwareIndexBufferSharedPtr buffer=HardwareBufferManager::getSingleton().createIndexBuffer(
     indices16?HardwareIndexBuffer::IT_16BIT:HardwareIndexBuffer::IT_32BIT,
     indexCount,
     HardwareBuffer::HBU_STATIC_WRITE_ONLY,
     false);
 buffer->writeData(0,buffer->getSizeInBytes(),indices16?static_cast<const void*>(indices16):indices32,true);
 result->indexData->indexBuffer=buffer;
 result->indexData->indexCount=indexCount;
 result->indexData->indexStart=0;
 {
  Vector3 low(1.0e9f,1.0e9f,1.0e9f),high(-1.0e9f,-1.0e9f,-1.0e9f);
  for(unsigned i=0;i<3*vertexCount;i+=3){
   if(low.x>vertices[i])low.x=vertices[i];if(low.y>vertices[i+1])low.y=vertices[i+1];if(low.z>vertices[i+2])low.z=vertices[i+2];
   if(high.x<vertices[i])high.x=vertices[i];if(high.y<vertices[i+1])high.y=vertices[i+1];if(high.z<vertices[i+2])high.z=vertices[i+2];
  }
  *minimum=low;*maximum=high;
  AxisAlignedBox bounds(low.x,low.y,low.z,high.x,high.y,high.z);
  result->bounds=bounds;
  result->radius=bounds.getHalfSize().length();
 }
 std::string name="sms"+StringConverter::toString(context->counter++);
 context->names[result]=name;
 LogManager::getSingleton().logMessage("RBX cr "+name,LML_NORMAL,false);
 return result;
}
}
