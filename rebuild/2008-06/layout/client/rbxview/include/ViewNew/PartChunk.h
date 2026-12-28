// PartChunk.h
// Declares PartChunk, Part, Decal, Texture.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "RenderLib/AggregateChunk.h"
#include "util/Events.h"
#include <boost/shared_ptr.hpp>
#include <boost/signals/connection.hpp>

struct NativeViewNewPartLayout;

namespace RBX
{
	class Instance;
	class PartInstance;
	struct CanAggregateChanged;
	class ViewBase;     // the views (ViewRbxGfx / ViewG3D, RTTI base RBX::ViewBase) pass `this`; only stored here
	class SpecialShape;
	class Decal;
	class Texture;

	namespace Reflection
	{
		class PropertyDescriptor;
	}

	namespace ViewNew
	{
		class PartChunk : public RenderBase::Chunk
		{
			friend struct ::NativeViewNewPartLayout;
		private:
			G3D::CoordinateFrame coordinateFrame;                               // +0x28
			boost::signals::scoped_connection childAddedConnection;             // +0x58
			boost::signals::scoped_connection childRemovedConnection;           // +0x6c
			boost::signals::scoped_connection ancestorChangedConnection;        // +0x80
			boost::signals::scoped_connection propertyChangedConnection;        // +0x94
			boost::signals::scoped_connection shapePropertyChangedConnection;   // +0xa8
		protected:
			boost::shared_ptr<PartInstance> partInstance;                       // +0xbc
			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> material;    // +0xc4
			bool materialInvalid;                                               // +0xc8
			G3D::ReferenceCountedPointer<RenderBase::Mesh> mesh;                // +0xcc
			ViewBase* view;                                                     // +0xd0
			SpecialShape* specialShape;                                         // +0xd4

		private:
			virtual void updateMesh() = 0;                                      // slot 10
		public:
			virtual ~PartChunk();                                               // 004e8250
			virtual bool castsShadows() const
			{
				return true;
			}
			virtual bool cullable() const
			{
				return true;
			}
		protected:
			PartChunk(float polygonOffset, const boost::shared_ptr<PartInstance>& partInstance, ViewBase* view); // 004eaae0
			void invalidateMesh();                                              // 004e6740
			void invalidateMaterial();                                          // 004e68b0
			virtual void onPropertyChanged(const Reflection::PropertyDescriptor* descriptor); // slot 11, 004e6a30
		public:
			virtual G3D::ReferenceCountedPointer<RenderBase::Mesh> getMesh();   // 004e6b50
			virtual const G3D::CoordinateFrame& cframe();                       // 004e5ff0
		private:
			// slots bound in the ctor (boost::bind RTTI .?AV?$bind_t@XV?$mf1@XVPartChunk@ViewNew@RBX@@V?$shared_ptr@
			// VInstance@RBX@@@boost@@... and mf0<void, PartChunk>)
			void onChildAdded(boost::shared_ptr<Instance> child);               // 004ea5e0
			void onChildRemoved(boost::shared_ptr<Instance> child);             // 004e73b0
			void onAncestorChanged(boost::shared_ptr<Instance> ancestor);       // 004e6520
			void onSpecialShapeChanged();
		};

		class Part : public PartChunk, public Listener<PartInstance, CanAggregateChanged>
		{
			friend struct ::NativeViewNewPartLayout;
		private:
			boost::signals::scoped_connection connection;                       // +0xdc (signal 009761d4, slot 004e73a0)

		public:
			Part(const boost::shared_ptr<PartInstance>& partInstance, ViewBase* view); // 004ebcc0
			virtual ~Part();                                                    // 004ea3e0
			virtual G3D::ReferenceCountedPointer<RenderBase::MaterialBase> getMaterial(); // 004eb190
		protected:
			virtual void onPropertyChanged(const Reflection::PropertyDescriptor* descriptor); // 004e6b00
			virtual void onEvent(const PartInstance* source, CanAggregateChanged event);   // 004e6400
		private:
			bool usesMegaTexture() const;                                       // 004e5f80 (reads PartInstance +0x1dc)
			void invalidate();                                                  // 004e73a0
			virtual void updateMesh();                                          // 004ef930
		};

		class Decal : public PartChunk
		{
			friend struct ::NativeViewNewPartLayout;
		private:
			boost::shared_ptr<RBX::Decal> decal;                                // +0xd8
			boost::signals::scoped_connection decalAncestorChangedConnection;   // +0xe0
			boost::signals::scoped_connection decalPropertyChangedConnection;   // +0xf4

		public:
			Decal(RBX::Decal* decal, PartInstance* partInstance, ViewBase* view); // 004eae10
			virtual ~Decal();                                                   // 004e8550
			virtual G3D::ReferenceCountedPointer<RenderBase::MaterialBase> getMaterial(); // 004ebe70
		protected:
			void onDecalPropertyChanged(const Reflection::PropertyDescriptor* descriptor);   // 004e6b90
			// 004e83b0 (2008 shape: re-parents through shared_from(dynamic_cast<PartInstance*>(decal->getParent())) and
			// refreshes while in the Workspace). Bodies of both ancestor slots and of 004e6520 / 004ea5e0 / 004e7ed0:
			// native-classes/ViewNewPartChunkRecovery2008.cpp.
			void onDecalAncestorChanged(boost::shared_ptr<Instance> ancestor);               // 004e83b0
		private:
			virtual void updateMesh();                                          // 004f0300
		};

		class Texture : public PartChunk
		{
			friend struct ::NativeViewNewPartLayout;
		private:
			boost::shared_ptr<RBX::Texture> decal;                              // +0xd8
			boost::signals::scoped_connection textureAncestorChangedConnection; // +0xe0
			boost::signals::scoped_connection texturePropertyChangedConnection; // +0xf4

		public:
			Texture(RBX::Texture* decal, PartInstance* partInstance, ViewBase* view); // 004eafd0
			virtual ~Texture();                                                 // 004e85f0
			virtual G3D::ReferenceCountedPointer<RenderBase::MaterialBase> getMaterial(); // 004ec070
		protected:
			void onTexturePropertyChanged(const Reflection::PropertyDescriptor* descriptor); // 004e6bc0
			void onTextureAncestorChanged(boost::shared_ptr<Instance> ancestor);             // 004e6630
		private:
			virtual void updateMesh();                                          // 004f0540
		};
	}
}
