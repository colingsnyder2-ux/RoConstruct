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

// ---- merged from Mesh_0ShadowSurface.cpp ----
struct Fn54A9F0Obj;

extern "C" int __fastcall fn_0054bf50(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6);
extern "C" int __fastcall fn_0054bfe0(void* self, int unusedEdx);
extern "C" void __fastcall fn_00481520(void* self, int unusedEdx);
extern "C" void __fastcall fn_004f0810(void* self, int unusedEdx);

extern "C" Fn54A9F0Obj* __fastcall fn_0054a9f0(Fn54A9F0Obj* self, int unusedEdx)
{
    char* p = (char*)self;
    // INFERRED: disassembly pushes no stack args to fn_0054bf50 here; the callee
    // reads them as garbage, so pass zeros to keep the call shape.
    fn_0054bf50(p, 0, 0, 0, 0, 0, 0, 0);
    fn_00481520(p + 0xc, 0);
    fn_0054bfe0(p + 0x18, 0);
    fn_00481520(p + 0x24, 0);
    fn_004f0810(p + 0x30, 0);
    return self;
}

// INFERRED: no headers were available, so the callee declarations below are
// local and written to produce the same mangled names as the originals.
namespace Wml {
    template <class Real>
    class ConvexHull3 {
    public:
        int GetType() const;
    };
}

namespace G3D {
    int iClamp(int val, int low, int hi);
}

// INFERRED: the owning class is unknown; the sub-object at +0xc is used as the hull.
struct FnObj_0054aca0 {
    char pad[0xc];
    Wml::ConvexHull3<float> hull;
};

extern "C" int __fastcall fn_0054aca0(FnObj_0054aca0* self, int unusedEdx, double x)
{
    // clamp((int)(GetType() * x), 0, GetType() - 1)
    int hi = self->hull.GetType() - 1;
    int n = self->hull.GetType();
    int v = (int)((double)n * x);
    return G3D::iClamp(v, 0, hi);
}
