// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /DNATIVE_SCENE_MANAGER_EXTERNAL_CONSTRUCTORS /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 004d7350 hand-written: unit copied whole from SceneManager2008.cpp (registry says ??_E, binary body is the scalar deleting dtor ??_G; exact as ??_G)
// roc-sym: ??_GSceneManager@RenderBase@RBX@@UAEPAXI@Z
// 2008-06 native RBX::RenderBase::Chunk (base members) and SceneManager / SimpleSceneManager (inactive).
// Rows: Chunk 004e8160 / 004e81d0 / 004e5b60 / 004e5b70, SceneManager 004d6f60 / 004d6f50 / 004d7350,
// SimpleSceneManager 004d7320 / 00458e90 (setSleeping, prerender). The chunk-array bodies (addToScene / addModel
// 004d7db0, removeFromScene 004d8320, removeModel 004d8380, clear 004d8310) use the RenderSceneBase chunkArray +0x8
// (RenderLib/RenderScene2008.h).
#include "RenderLib/SceneManager2008.h"
#include "OgreRbx/RbxEntity2008.h"
#include "RenderLib/RenderScene2008.h"

namespace RBX
{
	namespace RenderBase
	{
        inline void Chunk::releaseEntity()
        {
            if (subEntity)
                entity->removeSubEntity(subEntity);
            subEntity = NULL;
            entity = NULL;
        }

		Chunk::Chunk(float polygonOffset)
			: sortValue(0.0f),
			  polygonOffset(polygonOffset),
			  radius(G3D::inf())
		{
			RenderStats::chunkCount++;
			subEntity = NULL;
			entity = NULL;
		}

		Chunk::~Chunk()
		{
			RenderStats::chunkCount--;
			if (subEntity)
				entity->removeSubEntity(subEntity);
		}

		// dedup: RBX::RenderBase::Chunk::setSortValue defined in client_rbxview_RbxviewMiscC.cpp.obj




		// dedup: RBX::RenderBase::Chunk::getSortValue defined in client_rbxview_RbxviewMiscC.cpp.obj




#ifndef NATIVE_SCENE_MANAGER_EXTERNAL_CONSTRUCTORS
		SceneManager::SceneManager(RenderSceneBase* renderScene)
			: renderScene(renderScene)
		{
		}
#endif

		SceneManager::~SceneManager()
		{
		}

		void SceneManager::clearScene()
		{
			renderScene->chunkArray.clear();
		}

		void SceneManager::addToScene(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			renderScene->chunkArray.push_back(chunk);
		}

		void SceneManager::removeFromScene(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			renderScene->chunkArray.fastRemove(renderScene->chunkArray.findIndex(chunk));
		}

#ifndef NATIVE_SCENE_MANAGER_EXTERNAL_CONSTRUCTORS
		SimpleSceneManager::SimpleSceneManager(RenderSceneBase* renderScene)
			: SceneManager(renderScene)
		{
		}
#endif

		void SimpleSceneManager::invalidateModel(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool isSleeping)
		{
			chunk->releaseEntity();
		}

		void SimpleSceneManager::addModel(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			addToScene(chunk);
		}

		void SimpleSceneManager::removeModel(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			removeFromScene(chunk);
		}

		void SimpleSceneManager::clear()
		{
			clearScene();
		}

		void SimpleSceneManager::setSleeping(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool sleeping)
		{
		}

		void SimpleSceneManager::prerender(double time)
		{
		}
	}
}
