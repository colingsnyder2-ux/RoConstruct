// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 006832b0 Ogre::TwoDManager::render as its own unit (hand-written: Batch + VERTEX macros from OgreRbxNodeTwoDManager.cpp)
// PARKED: 61.78; original calls out-of-line std::list iterator operator*/++ (0042a8f0/00682ad0), ours inlines them (known, see OgreRbxNodeTwoDManager.cpp note)
#include "OgreRbxNode/TwoDManager2008.h"
#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include <OgreSceneManager.h>
#include <OgreTextureManager.h>
#include <OgreLogManager.h>
#include <OgreHardwareBufferManager.h>
#include <OgreTextureUnitState.h>
#include <OgreMatrix4.h>

namespace Ogre
{
	// INFERRED: Batch name/layout (see OgreRbxNodeTwoDManager.cpp)
	struct Batch {ResourceHandle texture; RenderOperation::OperationType points; int mode; unsigned count;};
#define VERTEXO(X,Y,U,V) *out++=(*i).X; *out++=(*i).Y; *out++=-1.0f; col=static_cast<RGBA*>(static_cast<void*>(out)); *col++=(*i).colour; out=static_cast<float*>(static_cast<void*>(col)); *out++=(*i).U; *out++=(*i).V;
#define VERTEX(X,Y,U,V) *out++=i->X; *out++=i->Y; *out++=-1.0f; col=static_cast<RGBA*>(static_cast<void*>(out)); *col++=i->colour; out=static_cast<float*>(static_cast<void*>(col)); *out++=i->U; *out++=i->V;
#define VERTEXL(X,Y,U,V) *out++=i->X; *out++=i->Y; *out++=-1.0f; col=static_cast<RGBA*>(static_cast<void*>(out)); *col++=i->colour; out=static_cast<float*>(static_cast<void*>(col)); *out++=i->U; *out=i->V;
#define VERTEXF(X,Y,U,V) out[1]=i->X; out+=2; *out++=i->Y; *out++=-1.0f; col=static_cast<RGBA*>(static_cast<void*>(out)); *col++=i->colour; out=static_cast<float*>(static_cast<void*>(col)); *out++=i->U; *out++=i->V;
#define VERTEXOF(X,Y,U,V) out[1]=(*i).X; out+=2; *out++=(*i).Y; *out++=-1.0f; col=static_cast<RGBA*>(static_cast<void*>(out)); *col++=(*i).colour; out=static_cast<float*>(static_cast<void*>(col)); *out++=(*i).U; *out++=(*i).V;
void TwoDManager::render() {
 RenderSystem* rs=Root::getSingleton().getRenderSystem();
 std::list<Quad>::iterator i,end;
 std::list<Batch> batches;
 if(!quads.empty()) {
 end=quads.end();
 i=quads.begin();
 unsigned need=0;
 for(;i!=end;i++) {if(i->operationType==4) need+=6; else if(i->mode==0) need+=8; else need+=2;}
 unsigned capacity=need;
 if(capacity<120)capacity=120;
 if(vertexBuffer.isNull() || vertexBuffer->getNumVertices()<capacity) {
  if(!vertexBuffer.isNull()){delete renderOp.vertexData; renderOp.vertexData=0; vertexBuffer.setNull();}
  createVertexBuffer(capacity);
  if(vertexBuffer.isNull()) {LogManager::getSingleton().logMessage("TwoDManager: failed to create hardware buffer\n",LML_NORMAL,false);return;}
 }
 float* buffer=static_cast<float*>(vertexBuffer->lock(HardwareBuffer::HBL_DISCARD));
 RGBA* col;
 i=quads.begin();
 Batch batch;
 batch.texture=i->texture; batch.points=i->operationType; batch.mode=i->mode; batch.count=0;
 while(i!=end) {
   unsigned n;
   float* out=buffer;
   if(batch.points==4) {
    VERTEX(left,bottom,u0,v1) VERTEX(right,top,u1,v0) VERTEX(left,top,u0,v0)
    VERTEX(left,bottom,u0,v1) VERTEX(right,top,u1,v0) VERTEX(right,bottom,u1,v1)
    n=6;
   } else {
    VERTEXL(left,top,u0,v0)
    if(batch.mode==0) {
     VERTEXF(right,top,u0,v0) VERTEX(right,top,u0,v0) VERTEX(right,bottom,u0,v0)
     VERTEX(right,bottom,u0,v0) VERTEX(left,bottom,u0,v0) VERTEX(left,bottom,u0,v0) VERTEXO(left,top,u0,v0)
     n=8;
    } else {VERTEXOF(right,bottom,u0,v0) n=2;}
   }
   batch.count+=n;
   buffer=out;
   i++;
   if(i==end || batch.texture!=i->texture || batch.points!=(*i).operationType) {
    batches.push_back(batch);
    if(i!=end) {batch.texture=i->texture; batch.points=i->operationType; batch.mode=i->mode; batch.count=0;}
   }
 }
 vertexBuffer->unlock(); prepareRenderState();
 TexturePtr current;
 std::list<Batch>::iterator last=batches.end();
 renderOp.vertexData->vertexStart=0;
 TexturePtr previous;
 std::list<Batch>::iterator b;
 for(b=batches.begin();b!=last;b++) {
  if(b->texture) {
   current=TextureManager::getSingleton().getByHandle((*b).texture);
   if(current.get()!=previous.get()) {
    rs->_setTexture(0,true,current); rs->_setTextureMatrix(0,Matrix4::IDENTITY);
    LayerBlendModeEx colour,alpha;
    colour.blendType=LBT_COLOUR;
    if(current->getName()=="ft0" || current->getFormat()==PF_A8) {
     colour.source2=LBS_DIFFUSE;colour.operation=LBX_SOURCE2;
    }else {colour.source2=LBS_CURRENT;colour.operation=LBX_SOURCE1;}
    colour.source1=LBS_TEXTURE;
    previous=current;
    alpha.blendType=LBT_ALPHA;alpha.source1=LBS_TEXTURE;alpha.source2=LBS_DIFFUSE;alpha.operation=LBX_SOURCE1;
    rs->_setTextureBlendMode(0,colour);rs->_setTextureBlendMode(0,alpha);
    rs->_setTextureUnitFiltering(0,FO_LINEAR,FO_LINEAR,FO_LINEAR);
   }
  }else {rs->_disableTextureUnit(0);previous.setNull();}
  renderOp.vertexData->vertexCount=b->count;renderOp.operationType=b->points;
  rs->_render(renderOp);renderOp.vertexData->vertexStart+=b->count;
 }
 quads.clear();
 }
}
}

