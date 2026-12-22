// =============================================================================
// Mesh.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/Mesh.cpp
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

#include "ViewNew/RenderBaseMesh.h"
#include "RenderLib/AggregateChunk2008.h"
#include "RenderLib/Material2008.h"
#include <OgreMesh.h>
#include <OgreLogManager.h>
#include <OgreStringConverter.h>
#include "OgreRbx/GeometryCreate2008.h"
#include "OgreRbx/RbxSubMesh2008.h"

namespace RBX { namespace RenderBase {
Mesh::VertexList Mesh::vertexRefCounts;
Mesh::VertexList Mesh::freeList;
G3D::MeshAlg::Geometry Mesh::visibleGeometry;
G3D::Array<G3D::Vector2> Mesh::texCoordArray;
G3D::Array<G3D::Vector3> Mesh::tangentArray;
bool Mesh::varDirty = true; // Original 00942ebc: geometry-upload dirty flag.
// INFERRED name: original 009738a1 marks the G3D vertex arrays dirty.
bool g3dVarDirty;
static int vertexRefCount;
unsigned int Mesh::allocVertex(const G3D::Vector3& vertex, const G3D::Vector3& normal, const G3D::Vector2& tex, bool share)
{
	if (!g3dVarDirty) g3dVarDirty = true;
	varDirty = true;
	unsigned int index;
	if (freeList.length() == 0) {
		index = visibleGeometry.vertexArray.size();
		// INFERRED disabled assertions: original release code retains the no-op loops.
		debugAssert(index == (unsigned)visibleGeometry.normalArray.size());
		visibleGeometry.vertexArray.append(vertex);
		debugAssert(index == (unsigned)visibleGeometry.normalArray.size());
		visibleGeometry.normalArray.append(normal);
		debugAssert(index == (unsigned)texCoordArray.size());
		texCoordArray.append(tex);
		debugAssert(index == (unsigned)tangentArray.size());
		tangentArray.append(G3D::Vector3::zero());
		debugAssert(index == (unsigned)vertexRefCounts.size());
		vertexRefCounts.append(1);
	} else {
		index = freeList.pop();
		visibleGeometry.vertexArray[index] = vertex;
		visibleGeometry.normalArray[index] = normal;
		texCoordArray[index] = tex;
		tangentArray[index] = G3D::Vector3::zero();
		debugAssert(index < (unsigned)vertexRefCounts.size());
		vertexRefCounts[index] = 1;
	}
	vertexRefCount++;
	return index;
}
void Mesh::initStatics()
{
	visibleGeometry.vertexArray.resize(1);
	visibleGeometry.normalArray.resize(1);
	texCoordArray.resize(1);
	tangentArray.resize(1);
	vertexRefCounts.resize(1);
	vertexRefCounts[0] = 1;
	freeList.clear();
}
unsigned int Mesh::allocVertex(unsigned int index, unsigned int count)
{
	// INFERRED disabled debug check; original release code retains a no-op loop.
	debugAssert(index < (unsigned)vertexRefCounts.size());
	vertexRefCounts[index] += count;
	vertexRefCount += count;
	return index;
}

void Mesh::freeVertex(unsigned int index)
{
	if (!vertexRefCounts.getCArray()) return;
	if (!vertexRefCounts.size()) return;
	// INFERRED disabled debug checks; original release code retains both no-op loops.
	debugAssert(index < (unsigned)vertexRefCounts.size());
	vertexRefCount--;
	int refCount = vertexRefCounts[index];
	debugAssert(refCount > 0);
	if (refCount == 1) {
		vertexRefCounts[index] = 0;
		freeList.push(index);
	} else {
		vertexRefCounts[index] = refCount - 1;
	}
}
} }

// ---- merged from mesh_14.cpp ----
namespace RBX { namespace RenderBase {
static bool init;
Mesh::Mesh()
{
	if (!init) {
		initStatics();
		init = true;
	}
	debugBoundingRadius = 0.0f;
	subMesh = NULL;
	meshKind = 0;
}
} }

// ---- merged from mesh_2.cpp ----
namespace RBX
{
	namespace RenderBase
	{
		AggregateChunk::AggregateChunk(const G3D::ReferenceCountedPointer<Chunk>& firstChunk)
			: Chunk(firstChunk->polygonOffset),
			  _castsShadows(firstChunk->castsShadows()),
			  _cullable(firstChunk->cullable())
		{
			if (!randomColors)
				material = firstChunk->getMaterial();

			RenderStats::aggregateChunkCount++;
			RenderStats::chunkCount--;

			if (randomColors)
			{
				material = createMaterial();
				material->appendLevel(NULL, (G3D::Color3::wheelRandom() + G3D::Color3::white()) / 2.0f, 0.0f, 50.0f, 0.0f, 0.0f);
			}
		}

		AggregateChunk::~AggregateChunk()
		{
			RenderStats::chunkCount++;
			RenderStats::aggregateChunkCount--;
			RenderStats::aggregatedChunkCount -= components.size();
		}

		bool AggregateChunk::cachesShadows() const
		{
			return true;
		}

		bool AggregateChunk::castsShadows() const
		{
			return _castsShadows;
		}

		bool AggregateChunk::cullable() const
		{
			return _cullable;
		}

		G3D::ReferenceCountedPointer<MaterialBase> AggregateChunk::getMaterial()
		{
			return material;
		}

		G3D::ReferenceCountedPointer<Mesh> AggregateChunk::getMesh()
		{
			return mesh;
		}

		const G3D::CoordinateFrame& AggregateChunk::cframe()
		{
			return _cframe;
		}
	}
}

template class G3D::ReferenceCountedPointer<G3D::VARArea>;
template class G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk>;
template class G3D::ReferenceCountedPointer<RBX::RenderBase::MaterialBase>;
template class std::_Container_base_aux_alloc_real<std::allocator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk> > >;

// ---- merged from Mesh_Level_invalidate.cpp ----
namespace Ogre { bool eraseSphere(const void*); } // original 00682150
namespace RBX { namespace RenderBase {
int levelsDestroyed; // inferred name; original 009738a8
Ogre::MeshPtr Mesh::sharedMesh;
static Ogre::GeometryContext* geometryContextForLevel()
{
    boost::call_once(Ogre::initializeGeometryContext, Ogre::geometryOnce);
    return Ogre::geometryContext;
}
void Mesh::Level::invalidate()
{
    dirty = true;
    if (subMesh) {
        delete subMesh;
        Ogre::eraseSphere(subMesh);
        Ogre::GeometryContext* context = geometryContextForLevel();
        boost::recursive_mutex::scoped_lock lock(context->mutex);
        debugAssert(context->names.find(subMesh) != context->names.end());
        Ogre::LogManager::getSingleton().logMessage("RBX rm " + context->names[subMesh]);
        context->names.erase(context->names.find(subMesh));
        subMesh = NULL;
    }
    if (vertexStart > 0) {
        debugAssert(!sharedMesh.isNull());
        unsigned int count = sharedMesh->getNumSubMeshes();
        debugAssert(vertexStart < (int)count);
        Ogre::IndexData*& data = sharedMesh->getSubMesh(vertexStart)->indexData;
        delete data;
        data = NULL;
        Ogre::LogManager::getSingleton().logMessage("RBX rm sm" + Ogre::StringConverter::toString(vertexStart));
        Ogre::eraseSphere(sharedMesh->getSubMesh(vertexStart));
    }
}
Mesh::Level::~Level()
{
    for (int i = 0; i < indexArray.size(); ++i)
        Mesh::freeVertex(indexArray[i]);
    invalidate();
    ++levelsDestroyed;
    if (!sharedMesh.isNull())
        sharedMesh->getNumSubMeshes();
}
} }
