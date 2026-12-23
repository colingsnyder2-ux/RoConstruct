// =============================================================================
// TwoDManager.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/appdraw/TwoDManager.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "OgreRbxNode/TwoDManager2008.h"
#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include <OgreSceneManager.h>
#include <OgreTextureManager.h>
#include <OgreLogManager.h>
#include <OgreHardwareBufferManager.h>
#include <OgreTextureUnitState.h>
#include <OgreMatrix4.h>
#include <OgreVertexIndexData.h>

namespace Ogre
{
	TwoDManager::TwoDManager()
	{
	}

	TwoDManager::~TwoDManager()
	{
	}

	void TwoDManager::setup(SceneManager* sceneManager, RenderTarget* target, uint8 queueId, bool afterQueue, bool flag)
	{
		this->afterQueue = afterQueue;
		this->queueId = queueId;
		this->sceneManager = sceneManager;
		this->target = target;
		this->flag = flag;
		vertexBuffer.setNull();
		sceneManager->addRenderQueueListener(this);
	}

	void TwoDManager::addQuad(String textureName, const G3D::Color4& color, Real left, Real top, Real right,
	                          Real bottom, Real u0, Real v0, Real u1, Real v1)
	{
		TexturePtr texture;

		Quad quad;
		quad.left = left;
		quad.top = top;
		quad.right = right;
		quad.bottom = bottom;
		quad.u0 = u0;
		quad.v0 = v0;
		quad.u1 = u1;
		quad.v1 = v1;

		RenderSystem* renderSystem = Root::getSingleton().getRenderSystem();
		renderSystem->convertColourValue(ColourValue(color.r, color.g, color.b, color.a), &quad.colour);
		quad.operationType = RenderOperation::OT_TRIANGLE_LIST;
		quad.mode = 0;

		if (textureName != "")
		{
			texture = TextureManager::getSingleton().getByName(textureName);
			if (texture.isNull())
				texture = TextureManager::getSingleton().load(textureName, "General");

			if (!texture.isNull())
			{
				quad.texture = texture.getPointer()->getHandle();
				if ((left == right) && (top == bottom))
				{
					texture.getPointer()->getWidth();
					texture.getPointer()->getHeight();
				}
			}
			else
				quad.texture = 0;
		}
		else
			quad.texture = 0;

		quads.push_back(quad);
	}

	void TwoDManager::primitive(RenderOperation::OperationType operationType, Real left, Real top, Real right,
	                            Real bottom, const G3D::Color4& color)
	{
		Quad quad;
		quad.left = left;
		quad.top = top;
		quad.right = right;
		quad.bottom = bottom;
		RenderSystem* renderSystem = Root::getSingleton().getRenderSystem();
		renderSystem->convertColourValue(ColourValue(color.r, color.g, color.b, color.a), &quad.colour);
		quad.texture = 0;
		quad.operationType = operationType;
		quad.mode = 0;
		quads.push_back(quad);
	}

	void TwoDManager::outlineRectangle(Real left, Real top, Real right, Real bottom, const G3D::Color4& color)
	{
		Quad quad;
		quad.left = left;
		quad.top = top;
		quad.right = right;
		quad.bottom = bottom;
		RenderSystem* renderSystem = Root::getSingleton().getRenderSystem();
		renderSystem->convertColourValue(ColourValue(color.r, color.g, color.b, color.a), &quad.colour);
		quad.texture = 0;
		quad.operationType = RenderOperation::OT_LINE_LIST;
		quad.mode = 1;
		quads.push_back(quad);
	}

	void TwoDManager::renderQueueStarted(uint8 queueGroupId, const String& invocation, bool& skipThisInvocation)
	{
		if (!afterQueue && queueGroupId == queueId)
			render();
	}

	void TwoDManager::renderQueueEnded(uint8 queueGroupId, const String& invocation, bool& repeatThisInvocation)
	{
		if (afterQueue && queueGroupId == queueId)
			render();
	}
	// INFERRED (owner rule 2026-11-11): Batch, createVertexBuffer 006829a0 and prepareRenderState 006825b0 names;
	struct Batch {ResourceHandle texture; RenderOperation::OperationType points; int mode; unsigned count;};
#define VERTEXO(X,Y,U,V) *out++=(*i).X; *out++=(*i).Y; *out++=-1.0f; col=static_cast<RGBA*>(static_cast<void*>(out)); *col++=(*i).colour; out=static_cast<float*>(static_cast<void*>(col)); *out++=(*i).U; *out++=(*i).V;
#define VERTEX(X,Y,U,V) *out++=i->X; *out++=i->Y; *out++=-1.0f; col=static_cast<RGBA*>(static_cast<void*>(out)); *col++=i->colour; out=static_cast<float*>(static_cast<void*>(col)); *out++=i->U; *out++=i->V;
#define VERTEXL(X,Y,U,V) *out++=i->X; *out++=i->Y; *out++=-1.0f; col=static_cast<RGBA*>(static_cast<void*>(out)); *col++=i->colour; out=static_cast<float*>(static_cast<void*>(col)); *out++=i->U; *out=i->V;
#define VERTEXF(X,Y,U,V) out[1]=i->X; out+=2; *out++=i->Y; *out++=-1.0f; col=static_cast<RGBA*>(static_cast<void*>(out)); *col++=i->colour; out=static_cast<float*>(static_cast<void*>(col)); *out++=i->U; *out++=i->V;
#define VERTEXOF(X,Y,U,V) out[1]=(*i).X; out+=2; *out++=(*i).Y; *out++=-1.0f; col=static_cast<RGBA*>(static_cast<void*>(out)); *col++=(*i).colour; out=static_cast<float*>(static_cast<void*>(col)); *out++=(*i).U; *out++=(*i).V;

void TwoDManager::prepareRenderState() {
 LayerBlendModeEx colour,alpha;
 RenderSystem* rs=Root::getSingleton().getRenderSystem();
 colour.blendType=LBT_COLOUR;colour.operation=LBX_SOURCE1;colour.source1=LBS_TEXTURE;
 alpha.blendType=LBT_ALPHA;alpha.operation=LBX_SOURCE1;alpha.source1=LBS_TEXTURE;
 TextureUnitState::UVWAddressingMode address={TextureUnitState::TAM_CLAMP,TextureUnitState::TAM_CLAMP,TextureUnitState::TAM_CLAMP};
 rs->_setWorldMatrix(Matrix4::IDENTITY);
 Matrix4 projection;
 if(flag) {
  Matrix4 view=Matrix4::IDENTITY;
  view[0][3]=-0.5f;view[1][3]=-0.5f;view[2][3]=0;
  view[0][0]=0.5f;view[1][1]=0.5f;view[2][2]=0;
  rs->_setViewMatrix(view);
  rs->_makeOrthoMatrix(Radian(Math::PI*0.5f),static_cast<float>(target->getWidth())/target->getHeight(),1,0,projection);
 }else {
  float nearPlane=target->getHeight()*0.5f;
  target->getHeight();
  Matrix4 view=Matrix4::IDENTITY;
  view.setTrans(Vector3(target->getWidth()*-0.5f,target->getHeight()*-0.5f,0));
  rs->_setViewMatrix(view);
  rs->_makeOrthoMatrix(Radian(Math::PI*0.5f),static_cast<float>(target->getWidth())/target->getHeight(),nearPlane,0,projection);
 }
 rs->_setProjectionMatrix(projection);
 rs->_setTextureMatrix(0,Matrix4::IDENTITY);
 rs->_setTextureCoordSet(0,0);
 rs->_setTextureCoordCalculation(0,TEXCALC_NONE);
 rs->_setTextureUnitFiltering(0,FO_LINEAR,FO_LINEAR,FO_LINEAR);
 rs->_setTextureBlendMode(0,colour);rs->_setTextureBlendMode(0,alpha);
 rs->_setTextureAddressingMode(0,address);
 rs->_disableTextureUnitsFrom(1);
 rs->setLightingEnabled(false);
 rs->_setFog(FOG_NONE,ColourValue::White,1,0,1);
 rs->_setCullingMode(CULL_NONE);
 rs->_setDepthBufferParams(false,false,CMPF_LESS_EQUAL);
 rs->_setColourBufferWriteEnabled(true,true,true,false);
 rs->setShadingType(SO_GOURAUD);
 rs->_setPolygonMode(PM_SOLID);
 rs->unbindGpuProgram(GPT_FRAGMENT_PROGRAM);rs->unbindGpuProgram(GPT_VERTEX_PROGRAM);
 rs->_setSceneBlending(SBF_SOURCE_ALPHA,SBF_ONE_MINUS_SOURCE_ALPHA);
 rs->_setAlphaRejectSettings(CMPF_ALWAYS_PASS,0);
}
}

#undef OGRE_NONCLIENT_BUILD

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

template class std::_Container_base_aux_alloc_real<std::allocator<Ogre::TwoDManager::Quad> >;
template class std::allocator<Ogre::TwoDManager::Quad>;
template class std::allocator<std::_List_nod<Ogre::TwoDManager::Quad,std::allocator<Ogre::TwoDManager::Quad> >::_Node *>;
