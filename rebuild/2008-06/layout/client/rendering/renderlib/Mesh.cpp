// Mesh.cpp
// Render mesh: shared vertex pool, detail levels, aggregation, drawing and shadow volumes.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/AggregateChunk.h"
#include <OgreLogManager.h>
#include <OgreStringConverter.h>
#include "OgreRbx/GeometryCreate.h"
#include "OgreRbx/RbxSubMesh.h"
#include "OgreRbx/VisualEngine.h"

namespace RBX
{
	namespace RenderBase
	{
		Mesh::VertexList Mesh::vertexRefCounts;
		Mesh::VertexList Mesh::freeList;
		G3D::MeshAlg::Geometry Mesh::visibleGeometry;
		G3D::Array<G3D::Vector2> Mesh::texCoordArray;
		G3D::Array<G3D::Vector3> Mesh::tangentArray;
		bool Mesh::varDirty = true; // Geometry-upload dirty flag.
		// INFERRED name: marks the G3D vertex arrays dirty.
		bool g3dVarDirty;
		static int vertexRefCount;

		// Adds a vertex to the pool, reusing a free slot or an identical vertex when shared.
		unsigned int Mesh::allocVertex(
		    const G3D::Vector3& vertex, const G3D::Vector3& normal, const G3D::Vector2& tex, bool share)
		{
			if (!g3dVarDirty)
				g3dVarDirty = true;
			varDirty = true;
			unsigned int index;
			if (freeList.length() == 0)
			{
				index = visibleGeometry.vertexArray.size();
				// INFERRED disabled assertions: original release code retains the no-op loops.
				debugAssert(index == static_cast<unsigned>(visibleGeometry.normalArray.size()));
				visibleGeometry.vertexArray.append(vertex);
				debugAssert(index == static_cast<unsigned>(visibleGeometry.normalArray.size()));
				visibleGeometry.normalArray.append(normal);
				debugAssert(index == static_cast<unsigned>(texCoordArray.size()));
				texCoordArray.append(tex);
				debugAssert(index == static_cast<unsigned>(tangentArray.size()));
				tangentArray.append(G3D::Vector3::zero());
				debugAssert(index == static_cast<unsigned>(vertexRefCounts.size()));
				vertexRefCounts.append(1);
			}
			else
			{
				index = freeList.pop();
				visibleGeometry.vertexArray[index] = vertex;
				visibleGeometry.normalArray[index] = normal;
				texCoordArray[index] = tex;
				tangentArray[index] = G3D::Vector3::zero();
				debugAssert(index < static_cast<unsigned>(vertexRefCounts.size()));
				vertexRefCounts[index] = 1;
			}
			vertexRefCount++;
			return index;
		}

		// Initialises the shared pool with one reserved shadow vertex.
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

		// Adds references to an existing pooled vertex.
		unsigned int Mesh::allocVertex(unsigned int index, unsigned int count)
		{
			// INFERRED disabled debug check; original release code retains a no-op loop.
			debugAssert(index < static_cast<unsigned>(vertexRefCounts.size()));
			vertexRefCounts[index] += count;
			vertexRefCount += count;
			return index;
		}

		// Drops a vertex reference and recycles the slot when unused.
		void Mesh::freeVertex(unsigned int index)
		{
			if (!vertexRefCounts.getCArray())
				return;
			if (!vertexRefCounts.size())
				return;
			// INFERRED disabled debug checks; original release code retains both no-op loops.
			debugAssert(index < static_cast<unsigned>(vertexRefCounts.size()));
			vertexRefCount--;
			int refCount = vertexRefCounts[index];
			debugAssert(refCount > 0);
			if (refCount == 1)
			{
				vertexRefCounts[index] = 0;
				freeList.push(index);
			}
			else
			{
				vertexRefCounts[index] = refCount - 1;
			}
		}

		static bool init;

		// Creates an empty mesh, initialising the shared pool on first use.
		Mesh::Mesh()
		{
			if (!init)
			{
				initStatics();
				init = true;
			}
			debugBoundingRadius = 0.0f;
			subMesh = NULL;
			meshKind = 0;
		}
	}
}

namespace Ogre
{
	bool eraseSphere(const void*);
}

namespace RBX
{
	namespace RenderBase
	{
		int levelsDestroyed; // INFERRED: name.
		Ogre::MeshPtr Mesh::sharedMesh;

		static Ogre::GeometryContext* geometryContextForLevel()
		{
			boost::call_once(Ogre::initializeGeometryContext, Ogre::geometryOnce);
			return Ogre::geometryContext;
		}

		// Discards the level's hardware submesh so it gets rebuilt.
		void Mesh::Level::invalidate()
		{
			dirty = true;
			if (subMesh)
			{
				delete subMesh;
				Ogre::eraseSphere(subMesh);
				Ogre::GeometryContext* context = geometryContextForLevel();
				boost::recursive_mutex::scoped_lock lock(context->mutex);
				debugAssert(context->names.find(subMesh) != context->names.end());
				Ogre::LogManager::getSingleton().logMessage("RBX rm " + context->names[subMesh]);
				context->names.erase(context->names.find(subMesh));
				subMesh = NULL;
			}
			if (vertexStart > 0)
			{
				debugAssert(!sharedMesh.isNull());
				unsigned int count = sharedMesh->getNumSubMeshes();
				debugAssert(vertexStart < static_cast<int>(count));
				Ogre::IndexData*& data = sharedMesh->getSubMesh(vertexStart)->indexData;
				delete data;
				data = NULL;
				Ogre::LogManager::getSingleton().logMessage("RBX rm sm" + Ogre::StringConverter::toString(vertexStart));
				Ogre::eraseSphere(sharedMesh->getSubMesh(vertexStart));
			}
		}

		// Releases the level's vertices and hardware data.
		Mesh::Level::~Level()
		{
			for (int i = 0; i < indexArray.size(); ++i)
				Mesh::freeVertex(indexArray[i]);
			invalidate();
			++levelsDestroyed;
			if (!sharedMesh.isNull())
				sharedMesh->getNumSubMeshes();
		}

		// Computes the bounding box of a set of placed mesh chunks.
		void Mesh::computeAABounds(
		    const std::vector<G3D::ReferenceCountedPointer<Chunk> >& chunkArray, G3D::Vector3& lo, G3D::Vector3& hi)
		{
			lo = G3D::Vector3::inf();
			hi = -G3D::Vector3::inf();

			std::vector<G3D::ReferenceCountedPointer<Chunk> >::const_iterator end = chunkArray.end();

			for (std::vector<G3D::ReferenceCountedPointer<Chunk> >::const_iterator iter = chunkArray.begin();
			    iter != end; ++iter)
			{
				const G3D::ReferenceCountedPointer<Chunk>& chunk = *iter;
				const G3D::ReferenceCountedPointer<Mesh>& srcMesh = chunk->getMesh();

				if (srcMesh.isNull())
				{
					continue;
				}

				const G3D::CoordinateFrame& cframe = chunk->cframe();
				LevelRef srcLevel = srcMesh->detailLevel(0.0f);
				const G3D::Array<unsigned int>& indexArray = srcLevel->indexArray;

				for (int i = 0; i < indexArray.size(); i++)
				{
					unsigned int index = indexArray[i];

					G3D::Vector3 v = cframe.pointToWorldSpace(visibleGeometry.vertexArray[index]);

					hi = hi.max(v);
					lo = lo.min(v);
				}
			}
		}

		using namespace G3D;

		// Merges many placed meshes into one mesh around a common centre.
		ReferenceCountedPointer<Mesh> Mesh::aggregate(
		    const std::vector<ReferenceCountedPointer<Chunk> >& chunks, CoordinateFrame& frame, float& radius)
		{
			ReferenceCountedPointer<Mesh> mesh = new Mesh;
			std::vector<ReferenceCountedPointer<Chunk> >::const_iterator end = chunks.end();
			Vector3 lowest, maximum;
			computeAABounds(chunks, lowest, maximum);
			frame.translation = (maximum + lowest) / 2.0f;
			frame.rotation = Matrix3::identity();
			radius = (maximum - lowest).magnitude() / 2.0;
			for (int detail = 0; detail < 1; detail++)
			{
				float quality = 0.3f;
				mesh->levels.append(new Level(RenderDevice::QUADS));
				ReferenceCountedPointer<Level> output = mesh->levels.last();
				for (std::vector<ReferenceCountedPointer<Chunk> >::const_iterator item = chunks.begin(); item != end;
				    ++item)
				{
					const ReferenceCountedPointer<Chunk>& chunk = *item;
					const ReferenceCountedPointer<Mesh>& child = chunk->getMesh();
					if (child.isNull())
						continue;
					const CoordinateFrame& cframe = chunk->cframe();
					ReferenceCountedPointer<Level> lvl = child->detailLevel(quality);
					Array<unsigned>& list = lvl->indexArray;
					CoordinateFrame local = frame.inverse() * cframe;
					do
					{
					} while (0);
					bool v328 = detail != 0;
					for (int i = 0; i < list.size(); i++)
					{
						unsigned index = list[i];
						Vector3 vertex = local.pointToWorldSpace(visibleGeometry.vertexArray[index]);
						Vector3 n = local.vectorToWorldSpace(visibleGeometry.normalArray[index]);
						Vector2 uv = texCoordArray[index];
						output->indexArray.append(allocVertex(vertex, n, uv, v328));
					}
				}
			}
			{
				ShadowSurface& shadow = mesh->shadowSurface;
				shadow.dropShadowGeometry = mesh->levels[0];
				int vertexOffset = 0, edgeOffset = 0, faceOffset = 0;
				for (std::vector<ReferenceCountedPointer<Chunk> >::const_iterator item = chunks.begin(); item != end;
				    ++item)
				{
					const ReferenceCountedPointer<Chunk>& chunk = *item;
					const ReferenceCountedPointer<Mesh>& child = chunk->getMesh();
					if (child.isNull())
						continue;
					ShadowSurface& s = child->shadowSurface;
					const CoordinateFrame& cframe = chunk->cframe();
					CoordinateFrame local = frame.inverse() * cframe;
					for (int i = 0; i < s.faceNormalArray.size(); i++)
						shadow.faceNormalArray.append(local.vectorToWorldSpace(s.faceNormalArray[i]));
					for (int i = 0; i < s.geometry.size(); i++)
						shadow.geometry.append(local.pointToWorldSpace(s.geometry[i]));
					for (int i = 0; i < s.edgeArray.size(); i++)
					{
						const MeshAlg::Edge& edge = s.edgeArray[i];
						MeshAlg::Edge& added = shadow.edgeArray.next();
						for (int j = 0; j < 2; j++)
						{
							added.vertexIndex[j] = edge.vertexIndex[j] + vertexOffset;
							added.faceIndex[j] = edge.faceIndex[j] + faceOffset;
						}
					}
					for (int i = 0; i < s.faceArray.size(); i++)
					{
						const MeshAlg::Face& face = s.faceArray[i];
						MeshAlg::Face& added = shadow.faceArray.next();
						// Copies exactly two edge slots.
						for (int j = 0; j < 2; j++)
							added.edgeIndex[j] = face.edgeIndex[j] + edgeOffset;
						for (int j = 0; j < 3; j++)
							added.vertexIndex[j] = face.vertexIndex[j] + vertexOffset;
					}
					edgeOffset += s.edgeArray.size();
					vertexOffset += s.geometry.size();
					faceOffset += s.faceArray.size();
				}
			}
			mesh->debugBoundingRadius = radius;
			return mesh;
		}

		// Uploads changed vertex data to the Ogre hardware buffers.
		void Mesh::updateGeometry(Ogre::GeometryBuilder* engine)
		{
			if (!varDirty)
				return;
			if (visibleGeometry.vertexArray.size() == 0)
				return;
			if (!sharedMesh.isNull())
			{
				engine->update(sharedMesh, &visibleGeometry.vertexArray[0].x, visibleGeometry.vertexArray.size(),
				    &visibleGeometry.normalArray[0].x, NULL, &texCoordArray[0].x, NULL, NULL);
				varDirty = false;
			}
			else if (sharedMesh.isNull())
			{
				sharedMesh = engine->create("rbxvb", "General", &visibleGeometry.vertexArray[0].x,
				    visibleGeometry.vertexArray.size(), &visibleGeometry.normalArray[0].x, NULL, &texCoordArray[0].x,
				    NULL, NULL);
				Ogre::LogManager::getSingleton().logMessage(std::string("create mesh=") + sharedMesh->getName() + "\n");
				varDirty = false;
				levelsDestroyed = 0;
			}
		}

		G3D::VAR Mesh::vertexVAR;
		G3D::VAR Mesh::normalVAR;
		G3D::VAR Mesh::texCoordVAR;
		G3D::VAR Mesh::tangentVAR;

		// Rebuilds the OpenGL vertex buffers when geometry changed.
		void Mesh::makeVAR()
		{
			if (!g3dVarDirty)
				return;
			GLenum e = glGetError();
			while (e != GL_NO_ERROR)
				e = glGetError();
			G3D::VARAreaRef area =
			    G3D::VARArea::create(visibleGeometry.vertexArray.size() * (3 * sizeof(G3D::Vector3) + sizeof(G3D::Vector2)) + 1024, G3D::VARArea::WRITE_ONCE);
			vertexVAR = G3D::VAR(visibleGeometry.vertexArray, area);
			normalVAR = G3D::VAR(visibleGeometry.normalArray, area);
			texCoordVAR = G3D::VAR(texCoordArray, area);
			tangentVAR = G3D::VAR(tangentArray, area);
			g3dVarDirty = false;
		}

		// Binds the vertex buffers to start drawing.
		void Mesh::beginRender(G3D::RenderDevice* rd, bool useTexCoords, bool useTangent)
		{
			makeVAR();
			if (g3dVarDirty)
				return;
			debugAssert(rd); // inferred disabled invariant
			rd->beginIndexedPrimitives();
			if (vertexVAR.valid())
				rd->setVertexArray(vertexVAR);
			if (normalVAR.valid())
				rd->setNormalArray(normalVAR);
			if (useTexCoords && texCoordVAR.valid())
				rd->setTexCoordArray(0, texCoordVAR);
			if (useTangent && tangentVAR.valid())
				rd->setTexCoordArray(2, tangentVAR);
		}

		// Updates the reserved shadow vertex.
		void Mesh::setShadowVertex(const G3D::Vector3& v)
		{
			debugAssert(!visibleGeometry.vertexArray.empty()); // inferred disabled invariant
			visibleGeometry.vertexArray[0] = v;
			if (g3dVarDirty)
				makeVAR();
			else
				vertexVAR.set(0, v);
		}

		// Draws one detail level's indices.
		void Mesh::sendGeometry(const Level* level, G3D::RenderDevice* rd)
		{
			debugAssert(rd); // INFERRED disabled invariant in original release code.
			if (g3dVarDirty)
				return;
			if (!level)
				return;
			int size = level->indexArray.size();
			if (size > 0)
				rd->sendIndices(level->primitive, level->indexArray);
		}

		// Ends indexed drawing.
		void Mesh::endRender(G3D::RenderDevice* rd)
		{
			if (g3dVarDirty)
				return;
			rd->endIndexedPrimitives();
			debugAssert(rd); // INFERRED disabled invariant in original release code.
		}

		// INFERRED name: accesses the shared registry/once state.
		static Ogre::GeometryContext* geometryContextForMesh()
		{
			boost::call_once(Ogre::initializeGeometryContext, Ogre::geometryOnce);
			return Ogre::geometryContext;
		}

		// Frees the mesh's Ogre submesh and its registry name.
		Mesh::~Mesh()
		{
			if (subMesh)
			{
				delete subMesh;
				Ogre::GeometryContext* context = geometryContextForMesh();
				boost::recursive_mutex::scoped_lock lock(context->mutex);
				// INFERRED disabled invariant: original retains the release debugAssert loop here.
				debugAssert(context->names.find(subMesh) != context->names.end());
				Ogre::LogManager::getSingleton().logMessage("RBX rm " + context->names[subMesh] + " shd");
				context->names.erase(context->names.find(subMesh));
			}
		}

		const G3D::ReferenceCountedPointer<Mesh::Level> Mesh::detailLevel(float detail) const
		{
			int index = detailIndex(detail);
			return levels[index].getPointer();
		}

		// Builds the shadow volume of the mesh for a directional light.
		void Mesh::computeDirectionalShadowVolume(const G3D::CoordinateFrame& cframe, const G3D::Vector3& wsLightVector,
		    G3D::Array<int>& indexArray, G3D::Array<G3D::Vector3>& shadowVertex, bool generateLightCap) const
		{
			G3D::Vector3 objectLight = cframe.vectorToObjectSpace(wsLightVector);

			static G3D::Array<bool> backface;
			backface.resize(shadowSurface.faceNormalArray.size(), false);

			for (int f = 0; f < shadowSurface.faceNormalArray.size(); f++)
			{
				backface[f] = shadowSurface.faceNormalArray[f].dot(objectLight) < 0;
			}

			if (generateLightCap)
			{
				for (int f = 0; f < backface.size(); f++)
				{
					if (!backface[f])
					{
						unsigned int n =
						    shadowVertex.size(); // unsigned: append copies it into int temporaries
						indexArray.append(n, n + 1, n + 2);

						const G3D::MeshAlg::Face& face = shadowSurface.faceArray[f];
						const G3D::Vector3& v0 = shadowSurface.geometry[face.vertexIndex[0]];
						const G3D::Vector3& v1 = shadowSurface.geometry[face.vertexIndex[1]];
						const G3D::Vector3& v2 = shadowSurface.geometry[face.vertexIndex[2]];

						shadowVertex.append(
						    cframe.pointToWorldSpace(v0), cframe.pointToWorldSpace(v1), cframe.pointToWorldSpace(v2));
					}
				}
			}

			for (int e = 0; e < shadowSurface.edgeArray.size(); e++)
			{
				const G3D::MeshAlg::Edge& edge = shadowSurface.edgeArray[e];
				debugAssert(edge.faceIndex[0] >= 0); // inferred disabled invariant
				debugAssert(edge.faceIndex[1] >= 0); // inferred disabled invariant
				bool b0 = backface[edge.faceIndex[0]];
				bool b1 = backface[edge.faceIndex[1]];

				if (b0 != b1)
				{
					const G3D::Vector3& first = shadowSurface.geometry[edge.vertexIndex[0]];
					const G3D::Vector3& v0 = shadowSurface.geometry[edge.vertexIndex[1]]; // second edge vertex

					G3D::Vector3 wvertex0 = cframe.pointToWorldSpace(first), wvertex1 = cframe.pointToWorldSpace(v0);

					int base = shadowVertex.size(); // first new vertex index
					shadowVertex.append(wvertex0, wvertex1);

					int A; // int with the Array<int> index type: no conversion temporaries
					int B;

					if (b0)
					{
						A = base;
						B = base + 1;
					}
					else
					{
						A = base + 1;
						B = base;
					}

					indexArray.append(A, B, 0); // vertex 0 is the extruded point
				}
			}
		}

		Mesh::ShadowSurface::ShadowSurface() {}

		Mesh::ShadowSurface::~ShadowSurface() {}
	}
}

namespace Ogre
{
	GeometryContext* geometryContext;
	boost::once_flag geometryOnce = BOOST_ONCE_INIT;

	void initializeGeometryContext()
	{
		geometryContext = new GeometryContext;
	}
}

// Unrelated to Mesh: a Wild Magic vertex accessor.
namespace Wml
{
	class MTVertex
	{
	public:
		virtual ~MTVertex();
		int GetLabel() const;
		int m_iLabel;
	};

	int MTVertex::GetLabel() const
	{
		return m_iLabel;
	}
}

#pragma float_control(precise, on, push)

namespace RBX
{
	namespace RenderBase
	{
		// Creates the Ogre submesh for a level, splitting quads into triangles.
		void Mesh::Level::makeHWSubMesh(Ogre::GeometryBuilder* builder, Ogre::AxisAlignedBox& bounds)
		{
			if (dirty)
			{
				std::vector<unsigned int> indices;
				Ogre::SubMesh* subMesh;
				if (primitive == G3D::RenderDevice::QUADS)
				{
					indices.resize(indexArray.size() / 4 * 6);
					for (int i = 0; i < indexArray.size(); i += 4)
					{
						int quad = i / 4;
						indices[quad * 6] = indexArray[quad * 4];
						indices[quad * 6 + 1] = indexArray[quad * 4 + 1];
						indices[quad * 6 + 2] = indexArray[quad * 4 + 3];
						indices[quad * 6 + 3] = indexArray[quad * 4 + 3];
						indices[quad * 6 + 4] = indexArray[quad * 4 + 1];
						indices[quad * 6 + 5] = indexArray[quad * 4 + 2];
					}
					subMesh = builder->createIndices(sharedMesh, NULL, &indices[0], indices.size() / 3);
				}
				else
				{
					subMesh = builder->createIndices(sharedMesh, NULL, &indexArray[0], indexArray.size() / 3);
				}
				if (subMesh)
				{
					vertexStart = sharedMesh->getNumSubMeshes() - 1;
					dirty = false;
				}
				float minimum[3] = {1e9f, 1e9f, 1e9f};
				float maximum[3] = {-1e9f, -1e9f, -1e9f};
				const float* vertices = &visibleGeometry.vertexArray[0][0];
				for (int i = 0; i < indexArray.size(); ++i)
				{
					int k = indexArray[i] * 3;
					if (minimum[0] > vertices[k])
						minimum[0] = vertices[k];
					if (minimum[1] > vertices[k + 1])
						minimum[1] = vertices[k + 1];
					if (minimum[2] > vertices[k + 2])
						minimum[2] = vertices[k + 2];
					if (maximum[0] < vertices[k])
						maximum[0] = vertices[k];
					if (maximum[1] < vertices[k + 1])
						maximum[1] = vertices[k + 1];
					if (maximum[2] < vertices[k + 2])
						maximum[2] = vertices[k + 2];
				}
				bounds.setExtents(minimum[0], minimum[1], minimum[2], maximum[0], maximum[1], maximum[2]);
			}
			else
				Ogre::LogManager::getSingleton().logMessage("RBX makeHWSubMesh: should not be here");
		}

		// Creates the submesh for the shadow geometry.
		// INFERRED: the method name. The bounds are unused float[3]; the casts adapt them to the INFERRED
		// Vector3* parameters of createIndexed.
		void Mesh::makeShadowSubMesh(Ogre::GeometryBuilder* engine)
		{
			if (shadowVertices.size() && shadowIndices.size())
			{
				float maximum[3];
				float minimum[3];
				subMesh = engine->createIndexed(&shadowVertices[0][0], shadowVertices.size(), NULL, NULL, NULL,
				    &shadowIndices[0], NULL, shadowIndices.size() / 3, reinterpret_cast<Ogre::Vector3*>(minimum),
				    reinterpret_cast<Ogre::Vector3*>(maximum));
			}
		}

		// INFERRED name: the sub-mesh name counter read by makeSWSubMesh.
		static int subMeshNameCounter = 0;

		// Creates the level's submesh with its own compacted copy of the vertices.
		// INFERRED: the method name; the bounds are float[3] (no Vector3 ctor call,
		// as in makeShadowSubMesh). INFERRED local names: VC9 /Od orders function-scope locals by a hash of their names
		void Mesh::Level::makeSWSubMesh(Ogre::VisualEngine* engine, Ogre::AxisAlignedBox& bounds)
		{
			float min[3];
			char name[8];
			sprintf(name, "m%d", subMeshNameCounter++);
			G3D::Array<unsigned int>& vertexIndices = indexArray;
			std::vector<unsigned int> inds32;
			std::vector<unsigned short> ind16;
			std::vector<float> verts;
			std::vector<float> normals;
			float max[3];
			std::vector<float> texCoords;
			int k;
			std::map<unsigned int, unsigned int> vmap;
			unsigned int c = 0;
			for (int i = 0; i < vertexIndices.size(); ++i)
			{
				if (vmap.find(vertexIndices[i]) == vmap.end())
				{
					vmap[vertexIndices[i]] = c;
					++c;
				}
			}
			std::vector<unsigned int> unique(vmap.size());
			for (int i = 0; i < vertexIndices.size(); ++i)
				unique[vmap[vertexIndices[i]]] = vertexIndices[i];

			if (engine->getUseLargeVertexBuffer())
			{
				if (primitive == G3D::RenderDevice::QUADS)
				{
					inds32.resize(vertexIndices.size() / 4 * 6);
					for (k = 0; k < vertexIndices.size(); k += 4)
					{
						int quad = k / 4;
						inds32[quad * 6] = vmap[vertexIndices[quad * 4]];
						inds32[quad * 6 + 1] = vmap[vertexIndices[quad * 4 + 1]];
						inds32[quad * 6 + 2] = vmap[vertexIndices[quad * 4 + 3]];
						inds32[quad * 6 + 3] = vmap[vertexIndices[quad * 4 + 3]];
						inds32[quad * 6 + 4] = vmap[vertexIndices[quad * 4 + 1]];
						inds32[quad * 6 + 5] = vmap[vertexIndices[quad * 4 + 2]];
					}
					verts.resize(unique.size() * 3);
					normals.resize(unique.size() * 3);
					texCoords.resize(unique.size() * 2);
					for (k = 0; k < static_cast<int>(unique.size()); ++k)
					{
						int j;
						for (j = 0; j < 3; ++j)
						{
							verts[k * 3 + j] = visibleGeometry.vertexArray[unique[k]][j];
							normals[k * 3 + j] = visibleGeometry.normalArray[unique[k]][j];
						}
						for (j = 0; j < 2; ++j)
							texCoords[k * 2 + j] = texCoordArray[unique[k]][j];
					}
				}
				else if (primitive == G3D::RenderDevice::TRIANGLES)
				{
					inds32.resize(vertexIndices.size());
					for (k = 0; k < vertexIndices.size(); ++k)
						inds32[k] = vmap[vertexIndices[k]];
					verts.resize(unique.size() * 3);
					normals.resize(unique.size() * 3);
					texCoords.resize(unique.size() * 2);
					for (k = 0; k < static_cast<int>(unique.size()); ++k)
					{
						int j;
						for (j = 0; j < 3; ++j)
						{
							verts[k * 3 + j] = visibleGeometry.vertexArray[unique[k]][j];
							normals[k * 3 + j] = visibleGeometry.normalArray[unique[k]][j];
						}
						for (j = 0; j < 2; ++j)
							texCoords[k * 2 + j] = texCoordArray[unique[k]][j];
					}
				}
			}
			else
			{
				if (primitive == G3D::RenderDevice::QUADS)
				{
					ind16.resize(vertexIndices.size() / 4 * 6);
					for (k = 0; k < vertexIndices.size(); k += 4)
					{
						int quad = k / 4;
						ind16[quad * 6] = vmap[vertexIndices[quad * 4]];
						ind16[quad * 6 + 1] = vmap[vertexIndices[quad * 4 + 1]];
						ind16[quad * 6 + 2] = vmap[vertexIndices[quad * 4 + 3]];
						ind16[quad * 6 + 3] = vmap[vertexIndices[quad * 4 + 3]];
						ind16[quad * 6 + 4] = vmap[vertexIndices[quad * 4 + 1]];
						ind16[quad * 6 + 5] = vmap[vertexIndices[quad * 4 + 2]];
					}
					verts.resize(unique.size() * 3);
					normals.resize(unique.size() * 3);
					texCoords.resize(unique.size() * 2);
					for (k = 0; k < static_cast<int>(unique.size()); ++k)
					{
						int j;
						for (j = 0; j < 3; ++j)
						{
							verts[k * 3 + j] = visibleGeometry.vertexArray[unique[k]][j];
							normals[k * 3 + j] = visibleGeometry.normalArray[unique[k]][j];
						}
						for (j = 0; j < 2; ++j)
							texCoords[k * 2 + j] = texCoordArray[unique[k]][j];
					}
				}
				else if (primitive == G3D::RenderDevice::TRIANGLES)
				{
					ind16.resize(vertexIndices.size());
					for (k = 0; k < vertexIndices.size(); ++k)
						ind16[k] = vmap[vertexIndices[k]];
					verts.resize(unique.size() * 3);
					normals.resize(unique.size() * 3);
					texCoords.resize(unique.size() * 2);
					for (k = 0; k < static_cast<int>(unique.size()); ++k)
					{
						int j;
						for (j = 0; j < 3; ++j)
						{
							verts[k * 3 + j] = visibleGeometry.vertexArray[unique[k]][j];
							normals[k * 3 + j] = visibleGeometry.normalArray[unique[k]][j];
						}
						for (j = 0; j < 2; ++j)
							texCoords[k * 2 + j] = texCoordArray[unique[k]][j];
					}
				}
			}
			subMesh = reinterpret_cast<Ogre::GeometryBuilder*>(engine)->createIndexed(&verts[0], unique.size(),
			    &normals[0], NULL, &texCoords[0], engine->getUseLargeVertexBuffer() ? NULL : &ind16[0],
			    engine->getUseLargeVertexBuffer() ? &inds32[0] : NULL,
			    engine->getUseLargeVertexBuffer() ? inds32.size() / 3 : ind16.size() / 3,
			    reinterpret_cast<Ogre::Vector3*>(min), reinterpret_cast<Ogre::Vector3*>(max));
			bounds.setMinimum(min[0], min[1], min[2]);
			bounds.setMaximum(max[0], max[1], max[2]);
			dirty = false;
		}
	}
}
#pragma float_control(pop)

#include "ViewNew/RenderBaseMesh.h"

namespace RBX
{
	namespace RenderBase
	{
		// Merges duplicate vertices and records face and edge adjacency for shadow extrusion.
		void Mesh::computeShadowSurface(const LevelRef& level)
		{
			shadowSurface.dropShadowGeometry = level;
			shadowSurface.geometry.clear();

			G3D::Array<G3D::Vector3> rawGeometry;

			for (int i = 0; i < level->indexArray.size(); i++)
			{
				unsigned int index = level->indexArray[i];
				G3D::Vector3 v = visibleGeometry.vertexArray[index];
				rawGeometry.append(v);
			}

			G3D::Array<int> indexArray;

			if (level->primitive == G3D::RenderDevice::TRIANGLES)
			{
				G3D::MeshAlg::createIndexArray(level->indexArray.size(), indexArray);
			}
			else
			{
				G3D::Array<int> tmp;
				G3D::MeshAlg::createIndexArray(level->indexArray.size(), tmp);
				G3D::MeshAlg::toIndexedTriList(tmp, (G3D::MeshAlg::Primitive)level->primitive, indexArray);
			}

			G3D::Array<G3D::Vector3> newVertexPositions;
			G3D::Array<int> toNew;
			G3D::Array<int> toOld;
			G3D::MeshAlg::computeWeld(rawGeometry, shadowSurface.geometry, toNew, toOld);

			for (int i = 0; i < indexArray.size(); i++)
			{
				indexArray[i] = toNew[indexArray[i]];
			}

			G3D::Array<G3D::MeshAlg::Vertex> vertexArray;
			G3D::MeshAlg::computeAdjacency(
			    shadowSurface.geometry, indexArray, shadowSurface.faceArray, shadowSurface.edgeArray, vertexArray);

			for (int i = 0; i < shadowSurface.edgeArray.size(); i++)
			{
				for (int j = 0; j < 2; j++)
				{
					// INFERRED disabled invariant; original retains the no-op loop.
					debugAssert(shadowSurface.edgeArray[i].faceIndex[j] >= 0);
				}
			}

			shadowSurface.faceNormalArray.resize(shadowSurface.faceArray.size());

			for (int f = 0; f < shadowSurface.faceNormalArray.size(); f++)
			{
				G3D::Vector3 vertex[3];

				for (int i = 0; i < 3; i++)
				{
					vertex[i] = shadowSurface.geometry[shadowSurface.faceArray[f].vertexIndex[i]];
				}

				shadowSurface.faceNormalArray[f] = (vertex[1] - vertex[0]).cross(vertex[2] - vertex[0]).direction();
			}
		}
	}
}
