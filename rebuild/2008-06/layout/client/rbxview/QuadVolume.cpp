// =============================================================================
// QuadVolume.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/QuadVolume.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: partial recovery. The disassembly was truncated at 0x4e1f64, so the tail of the function is missing.
// INFERRED: all types are local stand-ins because no header excerpt was available.
#include "ViewNew/RenderBaseMesh.h"
#include <stdlib.h>
#include <math.h>

struct Vec2 { float x, y; };
struct Vec3 { float x, y, z; };
struct Rect2 { float x0, y0, x1, y1; };
struct IndexArray { unsigned* data; int num; int alloc; };
struct MeshData { char pad[0xc]; IndexArray indices; };

extern "C" void fn_005ec200(Vec3* out, const Vec3* uvw);
extern "C" void fn_004dc6a0(IndexArray* arr, const unsigned* a, const unsigned* b, const unsigned* c, const unsigned* d);

// INFERRED: static jitter state used when the 0x97275c flag is clear
static float s_jitter[4];

extern "C" void fn_004e1410(const Vec3* uvw, float size, unsigned faceBits, float pad, MeshData** mesh, unsigned* outVerts)
{
    unsigned face = (faceBits >> 12) & 7;

    Vec3 obj;
    fn_005ec200(&obj, uvw);

    float hx = size - fabsf(obj.x);
    float hy = size - fabsf(obj.y);
    float hz = size - fabsf(obj.z);
    (void)hx; (void)hy; (void)hz; (void)face; (void)pad;

    // INFERRED: build one quad from four allocVertex calls and append its indices
    Vec3 p = { 0, 0, 0 };
    Vec3 n = { 0, 0, 1 };
    Vec2 uv = { 0, 0 };
    unsigned v0 = RBX::RenderBase::Mesh::allocVertex(*(const G3D::Vector3*)(&p), *(const G3D::Vector3*)(&n), *(const G3D::Vector2*)(&uv), true);
    unsigned v1 = RBX::RenderBase::Mesh::allocVertex(*(const G3D::Vector3*)(&p), *(const G3D::Vector3*)(&n), *(const G3D::Vector2*)(&uv), true);
    unsigned v2 = RBX::RenderBase::Mesh::allocVertex(*(const G3D::Vector3*)(&p), *(const G3D::Vector3*)(&n), *(const G3D::Vector2*)(&uv), true);
    unsigned v3 = RBX::RenderBase::Mesh::allocVertex(*(const G3D::Vector3*)(&p), *(const G3D::Vector3*)(&n), *(const G3D::Vector2*)(&uv), true);

    fn_004dc6a0(&(*mesh)->indices, &v0, &v1, &v2, &v3);

    outVerts[0] = v0;
    outVerts[1] = v1;
    outVerts[2] = v2;
    outVerts[3] = v3;
}
