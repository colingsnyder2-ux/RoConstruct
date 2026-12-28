// TwoDManager.h
// Declares TwoDManager.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <list>
#include <OgreRenderQueueListener.h>
#include <OgreRenderOperation.h>
#include <OgreHardwareVertexBuffer.h>
#include <OgreHardwareIndexBuffer.h>
#include <OgreColourValue.h>
#include <OgreResource.h>
#include <G3D/Color4.h>

struct NativeOgreRbxNodeLayout;

namespace Ogre
{
	class SceneManager;
	class RenderTarget;

	class TwoDManager : public RenderQueueListener
	{
		friend struct ::NativeOgreRbxNodeLayout;

	public:
		struct Quad                                                         // 0x30 bytes (list node 0x38)
		{
			Real left;                                                      // +0x00
			Real top;                                                       // +0x04
			Real right;                                                     // +0x08
			Real bottom;                                                    // +0x0c
			Real u0;                                                        // +0x10
			Real v0;                                                        // +0x14
			Real u1;                                                        // +0x18
			Real v1;                                                        // +0x1c
			RGBA colour;                                                    // +0x20
			ResourceHandle texture;                                         // +0x24
			RenderOperation::OperationType operationType;                   // +0x28
			int mode;                                                       // +0x2c
		};

	private:
		SceneManager* sceneManager;                                         // +0x04
		uint8 queueId;                                                      // +0x08
		bool afterQueue;                                                    // +0x09
		bool flag;                                                          // +0x0a
		RenderTarget* target;                                               // +0x0c
		RenderOperation renderOp;                                           // +0x10
		HardwareVertexBufferSharedPtr vertexBuffer;                         // +0x24
		HardwareIndexBufferSharedPtr indexBuffer;                           // +0x30
		std::list<Quad> quads;                                              // +0x3c (size 0x58)

		void render();                                                      // 006832b0
		void createVertexBuffer(unsigned int count);                        // 006829a0 (INFERRED name)
		void prepareRenderState();                                          // 006825b0 (INFERRED name)

	public:
		TwoDManager();                                                      // 006831d0
		virtual ~TwoDManager();                                             // slot 0 00683240 / ??_G 00684390

		void setup(SceneManager* sceneManager, RenderTarget* target, uint8 queueId, bool afterQueue, bool flag);   // 00682560
		void addQuad(String textureName, const G3D::Color4& color, Real left, Real top, Real right, Real bottom,
		             Real u0, Real v0, Real u1, Real v1);                   // 00682d60
		void primitive(RenderOperation::OperationType operationType, Real left, Real top, Real right, Real bottom,
		               const G3D::Color4& color);                           // 00683000
		void outlineRectangle(Real left, Real top, Real right, Real bottom, const G3D::Color4& color);   // 006830b0

		virtual void renderQueueStarted(uint8 queueGroupId, const String& invocation,
		                                bool& skipThisInvocation);          // slot 1 006843b0
		virtual void renderQueueEnded(uint8 queueGroupId, const String& invocation,
		                              bool& repeatThisInvocation);          // slot 2 006843d0
	};
}
