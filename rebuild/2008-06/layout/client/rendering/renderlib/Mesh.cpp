// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/AggregateChunk2008.h"
#include "RenderLib/Material2008.h"
#include <OgreLogManager.h>
#include <OgreStringConverter.h>
#include "OgreRbx/GeometryCreate2008.h"
#include "OgreRbx/RbxSubMesh2008.h"
#include "ViewNew/RenderBaseMesh.h"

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
