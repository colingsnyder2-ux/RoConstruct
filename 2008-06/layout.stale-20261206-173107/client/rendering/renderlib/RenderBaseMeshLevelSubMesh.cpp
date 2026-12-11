// =============================================================================
// renderscene__RenderBaseMeshLevelSubMesh.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/renderscene__RenderBaseMeshLevelSubMesh.cpp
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
#include "OgreRbx/GeometryCreate2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include <OgreAxisAlignedBox.h>
#include <OgreLogManager.h>
#include <vector>
#include <map>
#include <stdio.h>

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
					if (minimum[0] > vertices[k]) minimum[0] = vertices[k];
					if (minimum[1] > vertices[k + 1]) minimum[1] = vertices[k + 1];
					if (minimum[2] > vertices[k + 2]) minimum[2] = vertices[k + 2];
					if (maximum[0] < vertices[k]) maximum[0] = vertices[k];
					if (maximum[1] < vertices[k + 1]) maximum[1] = vertices[k + 1];
					if (maximum[2] < vertices[k + 2]) maximum[2] = vertices[k + 2];
				}
				bounds.setExtents(minimum[0], minimum[1], minimum[2], maximum[0], maximum[1], maximum[2]);
			}
			else
				Ogre::LogManager::getSingleton().logMessage("RBX makeHWSubMesh: should not be here");
		}

		// INFERRED: the method name (registry placeholder func_0054a920). INFERRED: the bounds are float[3] like
		// at /Ob0); the casts only adapt them to the INFERRED Vector3* parameters of createIndexed.
		void Mesh::makeShadowSubMesh(Ogre::GeometryBuilder* engine)
		{
			if (shadowVertices.size() && shadowIndices.size())
			{
				float maximum[3];
				float minimum[3];
				subMesh = engine->createIndexed(&shadowVertices[0][0], shadowVertices.size(), NULL, NULL, NULL,
				                                &shadowIndices[0], NULL, shadowIndices.size() / 3,
				                                reinterpret_cast<Ogre::Vector3*>(minimum), reinterpret_cast<Ogre::Vector3*>(maximum));
			}
		}

		// INFERRED name (the 2007 analog g_unk0x00958798): the sub-mesh name counter 00973998 read by makeSWSubMesh.
		static int subMeshNameCounter = 0;

		// INFERRED: the method name (registry placeholder func_00549a50); the bounds are float[3] (no Vector3 ctor call,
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
			subMesh = reinterpret_cast<Ogre::GeometryBuilder*>(engine)->createIndexed(
				&verts[0], unique.size(), &normals[0], NULL, &texCoords[0],
				engine->getUseLargeVertexBuffer() ? NULL : &ind16[0],
				engine->getUseLargeVertexBuffer() ? &inds32[0] : NULL,
				engine->getUseLargeVertexBuffer() ? inds32.size() / 3 : ind16.size() / 3,
				reinterpret_cast<Ogre::Vector3*>(min), reinterpret_cast<Ogre::Vector3*>(max));
			bounds.setMinimum(min[0], min[1], min[2]);
			bounds.setMaximum(max[0], max[1], max[2]);
			dirty = false;
		}
	}
}
