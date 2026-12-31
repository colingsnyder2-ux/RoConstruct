#include <stdexcept>
#undef Status
#undef None
#include <cstdio>
#undef Status
#undef None
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/file-mesh-provider
#define NOMINMAX
#include <winsock2.h>
#undef Status
#undef None
// 2008-06 native RBX::ViewNew::FileMesh (inactive): the unit 00500780..00500c98 (/fp:fast like the other ViewNew units).
#include "ViewNew/RenderBaseMesh.h"
#undef Status
#include "ViewNew/FileMesh.h"
#undef Status
#undef None
#include <stdio.h>
#undef Status
#undef None
#include <exception>
#undef Status
#undef None
#include <string>
#undef Status
#undef None
#include <vector>
#undef Status
#undef None

#include <map>
#include <cstring>
#undef Status
#undef None
namespace RBX
{
	namespace ViewNew
	{
		// 00500780. Needs ContentProvider::requestContentFile(const ContentId&, Status*, std::string&) (00562670) and its
		// status enum (1 = succeeded); declarations live in this unit's file-mesh-provider profile.
		bool FileMesh::loadFromMeshFile(ContentProvider* provider, const G3D::Vector3& scale, MeshId meshFile)
		{
			try
			{
				std::string filename;
				if (provider->requestContentFile(meshFile, filename) != ContentProvider::Succeeded)
					return false;

				G3D::ReferenceCountedPointer<Level> level = new Level(G3D::RenderDevice::TRIANGLES);
				levels.append(level);

				std::vector<unsigned int> vertices;

				FILE* f = fopen(filename.c_str(), "r");
				// BROWSER: a mesh id can name a file that is no mesh (a picture): the face count was never set and vertices were added until memory ran out.
				if (!f)
					return false;
				fscanf(f, "version 1.00\n");
				int numFaces = 0;
				if (fscanf(f, "%d\n", &numFaces) != 1)
				{
					fclose(f);
					return false;
				}

				bool whole = true;   // BROWSER: stop at the end of a file which holds fewer faces than it says
				for (int i = 0; i < numFaces && whole; i++)
				{
					for (int j = 0; j < 3 && whole; j++)
					{
						float vx, vy, vz, nx, ny, nz, tu, tv, tw;
						if (fscanf(f, "[%f,%f,%f][%f,%f,%f][%f,%f,%f]", &vx, &vy, &vz, &nx, &ny, &nz, &tu, &tv, &tw) != 9)
						{
							whole = false;
							break;
						}

						G3D::Vector3 vertex = G3D::Vector3(vx, vy, vz) * 0.5f;
						G3D::Vector2 tex(tu, 1.0f - tv);
						G3D::Vector3 normal = G3D::Vector3(nx, ny, nz).direction();
						vertices.push_back(allocVertex(vertex * scale, normal, tex, true));
					}

					if (whole)
						level->indexArray.append(allocVertex(vertices[0], 1), allocVertex(vertices[1], 1), allocVertex(vertices[2], 1));

					for (size_t k = 0; k < vertices.size(); k++)
						freeVertex(vertices[k]);

					vertices.clear();
				}

				fclose(f);
			}
			catch (std::exception&)
			{
				return false;
			}
			return true;
		}

		// 00500b90
		G3D::ReferenceCountedPointer<RenderBase::Mesh> FileMesh::create(ContentProvider* provider, const G3D::Vector3& scale, MeshId meshFile)
		{
			// BROWSER: parts with the same mesh file and size share one mesh, as bricks already do (BrickMesh::create). Scripts that copy
			// models every second made the client parse the same files and build the same buffers again each time.
			static std::map<std::string, G3D::ReferenceCountedPointer<FileMesh> > shared;
			std::string key;
			if (provider->requestContentFile(meshFile, key) != ContentProvider::Succeeded)
				return NULL;
			const float s[3] = {scale.x, scale.y, scale.z};
			key.append(reinterpret_cast<const char*>(s), sizeof(s));
			G3D::ReferenceCountedPointer<FileMesh>& mesh = shared[key];
			if (mesh.isNull())
			{
				G3D::ReferenceCountedPointer<FileMesh> made = new FileMesh;
				if (!made->loadFromMeshFile(provider, scale, meshFile))
				{
					shared.erase(key);
					return NULL;
				}
				mesh = made;
				if (shared.size() > 256)   // a script that animates a mesh's scale makes a new size every step
				{
					G3D::ReferenceCountedPointer<RenderBase::Mesh> result = made;
					shared.clear();
					return result;
				}
			}
			return mesh;
		}
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class G3D::ReferenceCountedPointer<RBX::ViewNew::FileMesh>;
