// =============================================================================
// Vector3__Unit_004edb20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__Unit_004edb20.cpp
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

#include <RenderLib/Mesh.h>
#include <util/NormalId.h>

namespace RBX { namespace View {
class RenderSurfaceTypes
{
public:
    size_t data;
    RenderSurfaceTypes() : data(0) {}
    unsigned int hashCode() const { return data; }
    bool operator==(const RenderSurfaceTypes& other) const { return data == other.data; }
};
}}
inline unsigned int hashCode(const RBX::View::RenderSurfaceTypes& t) { return t.hashCode(); }

#include <G3D/Table.h>
#include <boost/thread/recursive_mutex.hpp>
#include <boost/thread/once.hpp>
#include <map>
#include <G3D/g3dmath.h>

void flushUnusedMeshCache();

namespace RBX
{
namespace View
{

class PBBMesh : public Render::Mesh
{
public:
    PBBMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes);
    char pad[0x8c - sizeof(Render::Mesh)];
};

template<class Mesh, size_t numMeshes>
class MeshFactory
{
public:
    struct Variations
    {
        G3D::ReferenceCountedPointer<Render::Mesh> meshes[numMeshes];
    };
    struct Cache
    {
        G3D::Table<RenderSurfaceTypes, G3D::Table<G3D::Vector3, Variations> > cache1;
        boost::recursive_mutex mutex;
        std::map<int, int> decalCache;
        std::map<int, int> textureCache;
        int count;
    };
    static Cache* cache;
    static boost::once_flag cacheOnce;
    static void initCache();
    static Mesh* create(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes);
};

template<class Mesh, size_t numMeshes>
Mesh* MeshFactory<Mesh, numMeshes>::create(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
{
    boost::call_once(initCache, cacheOnce);
    Cache* c = cache;
    boost::recursive_mutex::scoped_lock lock(c->mutex);

    if (!c->cache1.containsKey(surfaceTypes))
        c->cache1.set(surfaceTypes, G3D::Table<G3D::Vector3, Variations>());

    G3D::Table<G3D::Vector3, Variations>& sizeCache = c->cache1.get(surfaceTypes);

    if (!sizeCache.containsKey(size))
        sizeCache.set(size, Variations());

    Variations& variation = sizeCache.get(size);

    int index = G3D::iRandom(0, numMeshes - 1);
    G3D::ReferenceCountedPointer<Render::Mesh>& ref = variation.meshes[index];
    Mesh* mesh = static_cast<Mesh*>(ref.getPointer());
    if (!mesh)
    {
        mesh = new Mesh(size, surfaceTypes);
        ref = mesh;
        if (++c->count % 100 == 0)
        {
            G3D::ReferenceCountedPointer<Render::Mesh> keep = ref;
            flushUnusedMeshCache();
        }
    }
    return mesh;
}

template class MeshFactory<PBBMesh, 4>;
}
}
