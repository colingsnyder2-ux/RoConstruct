// SceneManager2008.h
// Scene managers of the 3D view.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "RenderLib/AggregateChunk2008.h"
#include <boost/noncopyable.hpp>
#include <map>
#include <set>

struct NativeRenderSceneLayout;

namespace RBX
{
	namespace RenderBase
	{
		class RenderSceneBase;

		class SceneManager
		{
			friend struct ::NativeRenderSceneLayout;
		protected:
			RenderSceneBase* renderScene;                             // +0x4

		public:
			virtual void invalidateModel(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool isSleeping) = 0;
			virtual void addModel(const G3D::ReferenceCountedPointer<Chunk>& chunk) = 0;
			virtual void removeModel(const G3D::ReferenceCountedPointer<Chunk>& chunk) = 0;
			virtual void clear() = 0;
			virtual void setSleeping(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool sleeping) = 0;
			virtual void prerender(double time) = 0;
			virtual ~SceneManager();                                  // 004d6f50

		protected:
			SceneManager(RenderSceneBase* renderScene) : renderScene(renderScene) {}               // 004d6f60
			void clearScene();                                        // inlined into SimpleSceneManager::clear 004d8310
			void addToScene(const G3D::ReferenceCountedPointer<Chunk>& chunk);      // 004d7db0
			void removeFromScene(const G3D::ReferenceCountedPointer<Chunk>& chunk); // 004d8320
		};

		class SimpleSceneManager : public SceneManager
		{
		public:
			// Out of line: no copy survives in the original (every caller, e.g. ViewRbxGfx::ViewRbxGfx 004d9a8a,
			// has it inlined); defining it here emits the vtable 00826b64 and ??_G for the slot check.
			SimpleSceneManager(RenderSceneBase* renderScene) : SceneManager(renderScene) {}

			virtual void invalidateModel(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool isSleeping); // 004d7320
			virtual void addModel(const G3D::ReferenceCountedPointer<Chunk>& chunk);       // 004d7db0
			virtual void removeModel(const G3D::ReferenceCountedPointer<Chunk>& chunk);    // 004d8380
			virtual void clear();                                                           // 004d8310
			virtual void setSleeping(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool sleeping); // 00458e90
			virtual void prerender(double time);                                            // 00458e90
		};

		class AggregatingSceneManager : public SceneManager
		{
			friend struct ::NativeRenderSceneLayout;
		public:
			static unsigned int aggregationSize; // 00942df8; unsigned comparison in 0053fd80; donor declaration agrees.
			class Bucket : public G3D::ReferenceCountedObject, public boost::noncopyable
			{
				friend struct ::NativeRenderSceneLayout;
			private:
				std::vector<G3D::ReferenceCountedPointer<Chunk> > queue;     // +0xc
			public:
				Bucket();                                                     // 00540390
				// implicit (virtual through ReferenceCountedObject) destructor 00540440: it does not store the
				// Bucket vtable, unlike a user-declared one
				bool dequeueSleepingChunk(const G3D::ReferenceCountedPointer<Chunk>& chunk);
				void addToQueue(const G3D::ReferenceCountedPointer<Chunk>& chunk);
				void optimize(AggregatingSceneManager& manager, double time);
				void clear();                                                 // 005404b0 (AggregatingSceneManager::clear 0053f704)
			};

			struct BucketKey
			{
				bool castsShadows;                                            // +0x0
				bool cullable;                                                // +0x1
				float polygonOffset;                                          // +0x4
				G3D::ReferenceCountedPointer<MaterialBase> material;              // +0x8

				BucketKey(const G3D::ReferenceCountedPointer<Chunk>& that);   // 0053f200
				bool operator<(const BucketKey& other) const;
			};

		private:
			std::map<BucketKey, G3D::ReferenceCountedPointer<Bucket> > buckets;            // +0x08
			std::set<G3D::WeakReferenceCountedPointer<Chunk> > invalidSleepingModels;      // +0x28
			std::set<G3D::WeakReferenceCountedPointer<Chunk> > invalidMovingModels;        // +0x48

			void deconstructAggregate(G3D::ReferenceCountedPointer<AggregateChunk> aggregate); // 005400f0 (by value:
			                                                                  // removeModel 0053f640 copies the RCP)
			void dequeueSleepingChunk(const G3D::ReferenceCountedPointer<Chunk>& chunk);        // 0053f470
			void queueSleepingChunk(const G3D::ReferenceCountedPointer<Chunk>& chunk);          // 0053f340

		public:
			AggregatingSceneManager(RenderSceneBase* renderScene);            // 0053f0d0
			virtual ~AggregatingSceneManager();                               // 0053f160

			virtual void invalidateModel(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool isSleeping); // 00540240
			virtual void addModel(const G3D::ReferenceCountedPointer<Chunk>& chunk);       // 0053f1e0
			virtual void removeModel(const G3D::ReferenceCountedPointer<Chunk>& chunk);    // 0053f580
			virtual void clear();                                                           // 0053f6a0
			virtual void setSleeping(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool sleeping); // 0053fa50
			virtual void prerender(double time);                                            // 0053fc00
		public:
			AggregatingSceneManager* sub_00540300(unsigned int flags);   // INFERRED: 00540300, placeholder name (identity tier), body byte-proved (Inferred_00540300.cpp)
		};
	}
}
