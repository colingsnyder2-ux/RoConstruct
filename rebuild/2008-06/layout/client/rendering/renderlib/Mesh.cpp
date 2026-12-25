// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/AggregateChunk2008.h"
#include "RenderLib/Material2008.h"
#include <OgreLogManager.h>
#include <OgreStringConverter.h>
#include "OgreRbx/GeometryCreate2008.h"
#include "OgreRbx/RbxSubMesh2008.h"
#include "ViewNew/RenderBaseMesh.h"
#include "OgreRbx/VisualEngine2008.h"

namespace RBX
{
	namespace RenderBase
	{
		Mesh::VertexList Mesh::vertexRefCounts;
		Mesh::VertexList Mesh::freeList;
		G3D::MeshAlg::Geometry Mesh::visibleGeometry;
		G3D::Array<G3D::Vector2> Mesh::texCoordArray;
		G3D::Array<G3D::Vector3> Mesh::tangentArray;
		bool Mesh::varDirty = true; // Original 00942ebc: geometry-upload dirty flag.
		// INFERRED name: original 009738a1 marks the G3D vertex arrays dirty.
		bool g3dVarDirty;
		static int vertexRefCount;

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
			}
			else
			{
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
			if (!vertexRefCounts.getCArray())
				return;
			if (!vertexRefCounts.size())
				return;
			// INFERRED disabled debug checks; original release code retains both no-op loops.
			debugAssert(index < (unsigned)vertexRefCounts.size());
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

template class G3D::ReferenceCountedPointer<G3D::VARArea>;
template class G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk>;
template class G3D::ReferenceCountedPointer<RBX::RenderBase::MaterialBase>;
template class std::_Container_base_aux_alloc_real<
    std::allocator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk> > >;

namespace Ogre
{
	bool eraseSphere(const void*);
} // original 00682150

namespace RBX
{
	namespace RenderBase
	{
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

		ReferenceCountedPointer<Mesh> Mesh::aggregate(
		    const std::vector<ReferenceCountedPointer<Chunk> >& chunks, CoordinateFrame& frame, float& radius)
		{
			ReferenceCountedPointer<Mesh> mesh = new Mesh;
			std::vector<ReferenceCountedPointer<Chunk> >::const_iterator end = chunks.end();
			Vector3 v334, maximum;
			computeAABounds(chunks, v334, maximum);
			frame.translation = (maximum + v334) / 2.0f;
			frame.rotation = Matrix3::identity();
			radius = (maximum - v334).magnitude() / 2.0;
			for (int detail = 0; detail < 1; detail++)
			{
				float quality = 0.3f;
				mesh->levels.append(new Level(RenderDevice::QUADS));
				ReferenceCountedPointer<Level> output = mesh->levels.last();
				for (std::vector<ReferenceCountedPointer<Chunk> >::const_iterator item = chunks.begin(); item != end;
				    ++item)
				{
					const ReferenceCountedPointer<Chunk>& v369 = *item;
					const ReferenceCountedPointer<Mesh>& v323 = v369->getMesh();
					if (v323.isNull())
						continue;
					const CoordinateFrame& v368 = v369->cframe();
					ReferenceCountedPointer<Level> v335 = v323->detailLevel(quality);
					Array<unsigned>& v352 = v335->indexArray;
					CoordinateFrame v338 = frame.inverse() * v368;
					do
					{
					} while (0);
					bool v328 = detail != 0;
					for (int i = 0; i < v352.size(); i++)
					{
						unsigned v289 = v352[i];
						Vector3 v332 = v338.pointToWorldSpace(visibleGeometry.vertexArray[v289]);
						Vector3 v362 = v338.vectorToWorldSpace(visibleGeometry.normalArray[v289]);
						Vector2 v353 = texCoordArray[v289];
						output->indexArray.append(allocVertex(v332, v362, v353, v328));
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
					const ReferenceCountedPointer<Chunk>& v369 = *item;
					const ReferenceCountedPointer<Mesh>& v323 = v369->getMesh();
					if (v323.isNull())
						continue;
					ShadowSurface& v306 = v323->shadowSurface;
					const CoordinateFrame& v368 = v369->cframe();
					CoordinateFrame v338 = frame.inverse() * v368;
					for (int i = 0; i < v306.faceNormalArray.size(); i++)
						shadow.faceNormalArray.append(v338.vectorToWorldSpace(v306.faceNormalArray[i]));
					for (int i = 0; i < v306.geometry.size(); i++)
						shadow.geometry.append(v338.pointToWorldSpace(v306.geometry[i]));
					for (int i = 0; i < v306.edgeArray.size(); i++)
					{
						const MeshAlg::Edge& edge = v306.edgeArray[i];
						MeshAlg::Edge& added = shadow.edgeArray.next();
						for (int j = 0; j < 2; j++)
						{
							added.vertexIndex[j] = edge.vertexIndex[j] + vertexOffset;
							added.faceIndex[j] = edge.faceIndex[j] + faceOffset;
						}
					}
					for (int i = 0; i < v306.faceArray.size(); i++)
					{
						const MeshAlg::Face& face = v306.faceArray[i];
						MeshAlg::Face& added = shadow.faceArray.next();
						// Native loop copies exactly two edge slots, including its original behavior.
						for (int j = 0; j < 2; j++)
							added.edgeIndex[j] = face.edgeIndex[j] + edgeOffset;
						for (int j = 0; j < 3; j++)
							added.vertexIndex[j] = face.vertexIndex[j] + vertexOffset;
					}
					edgeOffset += v306.edgeArray.size();
					vertexOffset += v306.geometry.size();
					faceOffset += v306.faceArray.size();
				}
			}
			mesh->debugBoundingRadius = radius;
			return mesh;
		}

		extern int levelsDestroyed; // original 009738a8; shared with Level destructor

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

		extern bool g3dVarDirty;
		G3D::VAR Mesh::vertexVAR;
		G3D::VAR Mesh::normalVAR;
		G3D::VAR Mesh::texCoordVAR;
		G3D::VAR Mesh::tangentVAR;

		void Mesh::makeVAR()
		{
			if (!g3dVarDirty)
				return;
			{
				GLenum e = glGetError();
				while (e != GL_NO_ERROR)
					e = glGetError();
				G3D::VARAreaRef area =
				    G3D::VARArea::create(visibleGeometry.vertexArray.size() * 44 + 1024, G3D::VARArea::WRITE_ONCE);
				vertexVAR = G3D::VAR(visibleGeometry.vertexArray, area);
				normalVAR = G3D::VAR(visibleGeometry.normalArray, area);
				texCoordVAR = G3D::VAR(texCoordArray, area);
				tangentVAR = G3D::VAR(tangentArray, area);
				g3dVarDirty = false;
			}
		}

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

		void Mesh::setShadowVertex(const G3D::Vector3& v)
		{
			debugAssert(visibleGeometry.vertexArray.size() > 0); // inferred disabled invariant
			visibleGeometry.vertexArray[0] = v;
			if (g3dVarDirty)
				makeVAR();
			else
				vertexVAR.set(0, v);
		}
	}
}

namespace RBX
{
	namespace RenderBase
	{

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

		void Mesh::endRender(G3D::RenderDevice* rd)
		{
			if (g3dVarDirty)
				return;
			rd->endIndexedPrimitives();
			debugAssert(rd); // INFERRED disabled invariant in original release code.
		}
	}
}

namespace RBX
{
	namespace RenderBase
	{
		// INFERRED name: original 0054ab40 accesses the shared registry/once state.
		static Ogre::GeometryContext* geometryContextForMesh()
		{
			boost::call_once(Ogre::initializeGeometryContext, Ogre::geometryOnce);
			return Ogre::geometryContext;
		}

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
	}
}

namespace RBX
{
	namespace RenderBase
	{
		const G3D::ReferenceCountedPointer<Mesh::Level> Mesh::detailLevel(float detail) const
		{
			int index = detailIndex(detail);
			return levels[index].getPointer();
		}
	}
}

namespace RBX
{
	namespace RenderBase
	{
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
						    shadowVertex.size(); // 00549050 copies n into a conversion temporary before append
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

					int v1 = shadowVertex.size(); // first new vertex index
					shadowVertex.append(wvertex0, wvertex1);

					int A; // int with the Array<int> index type: no conversion temporaries at 00549050
					int B;

					if (b0)
					{
						A = v1;
						B = v1 + 1;
					}
					else
					{
						A = v1 + 1;
						B = v1;
					}

					indexArray.append(A, B, 0);
				}
			}
		}

	}
}

namespace RBX
{
	namespace RenderBase
	{
		Mesh::ShadowSurface::ShadowSurface() {}

		Mesh::ShadowSurface::~ShadowSurface() {}
	}
}

template G3D::Array<G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh::Level> >::Array();
template G3D::Array<G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh::Level> >::~Array();
template std::vector<unsigned short>::vector();
template std::vector<unsigned short>::~vector();
template std::vector<G3D::Vector3>::vector();
template std::vector<G3D::Vector3>::~vector();
template void G3D::Array<int>::append(const int&);
template void G3D::Array<int>::push(const int&);
template int G3D::Array<int>::pop(bool);
template int& G3D::Array<int>::operator[](int);
template int& G3D::Array<int>::operator[](unsigned int);
template int G3D::Array<int>::length() const;
template void G3D::Array<int>::clear();
template void G3D::Array<G3D::Vector2>::resize(int);
template void G3D::Array<G3D::Vector2>::append(const G3D::Vector2&);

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
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
extern "C" void(__cdecl* _imp___invalid_parameter_noinfo)();

struct Element
{
	float x, y, z;
};

struct ElementVector
{
	char header[12]; // INFERRED: _Myfirst at +0xc per assembly
	Element* _Myfirst;

	unsigned int size() const;
	Element& at(unsigned int _Pos);
};

Element& ElementVector::at(unsigned int _Pos)
{
	if (_Pos >= size())
		_imp___invalid_parameter_noinfo();

	do
	{
	} while (false);

	return _Myfirst[_Pos];
}
#pragma float_control(pop)

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

namespace RBX
{
	namespace RenderBase
	{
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

		// INFERRED: the method name. INFERRED: the bounds are float[3] like
		// at /Ob0); the casts only adapt them to the INFERRED Vector3* parameters of createIndexed.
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

		// INFERRED name (the 2007 analog g_unk0x00958798): the sub-mesh name counter 00973998 read by makeSWSubMesh.
		static int subMeshNameCounter = 0;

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
					for (k = 0; k < (int)unique.size(); ++k)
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
					for (k = 0; k < (int)unique.size(); ++k)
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
					for (k = 0; k < (int)unique.size(); ++k)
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
					for (k = 0; k < (int)unique.size(); ++k)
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
