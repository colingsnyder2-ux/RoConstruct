// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: partial draft. The disassembly was truncated, so the tail of the function is missing.
// INFERRED: no native headers were shown, so the types are file-local stand-ins.
#include "ViewNew/RenderBaseMesh.h"
#include <G3D/Array.h>
#include <stdlib.h>
#include <math.h>

struct Vec2 { float x, y; };
struct Vec3 { float x, y, z; };
struct Rect2D { Vec2 lo, hi; };
struct UIntArray;

extern "C" Vec3* __cdecl fn_005ec220(Vec3* out, const Vec3* uvw);

struct MeshOut { UIntArray* indexArrayBase() { return 0; } };

// INFERRED: arg layout from [ebp+8..0x1c]: uvw, extent, packed face bits, scale, mesh**, out[4]
extern "C" void __cdecl fn_004e2040(const Vec3* uvw, float extent, unsigned packed,
                                    float scale, char** mesh, unsigned* out)
{
    unsigned face = (packed >> 15) & 7;
    Vec3 o;
    fn_005ec220(&o, uvw);
    float ax = fabsf(o.x), ay = fabsf(o.y), az = fabsf(o.z);
    float hx = extent - az;
    float hy = extent - ay;
    float hz = extent - ax;
    (void)hx; (void)hy; (void)hz; (void)face; (void)scale;

    Vec3 n = { 0, 0, 1 };
    Vec3 p = { 0, 0, 0 };
    Vec2 uv = { 0, 0 };
    unsigned v0 = RBX::RenderBase::Mesh::allocVertex(*(const G3D::Vector3*)(&p), *(const G3D::Vector3*)(&n), *(const G3D::Vector2*)(&uv), true);
    unsigned v1 = RBX::RenderBase::Mesh::allocVertex(*(const G3D::Vector3*)(&p), *(const G3D::Vector3*)(&n), *(const G3D::Vector2*)(&uv), true);
    unsigned v2 = RBX::RenderBase::Mesh::allocVertex(*(const G3D::Vector3*)(&p), *(const G3D::Vector3*)(&n), *(const G3D::Vector2*)(&uv), true);
    unsigned v3 = RBX::RenderBase::Mesh::allocVertex(*(const G3D::Vector3*)(&p), *(const G3D::Vector3*)(&n), *(const G3D::Vector2*)(&uv), true);
    ((G3D::Array<unsigned int>*)((UIntArray*)(*mesh + 0xc)))->append(*(const unsigned int*)(&v0), *(const unsigned int*)(&v1), *(const unsigned int*)(&v2), *(const unsigned int*)(&v3));
    out[0] = v0; out[1] = v1; out[2] = v2; out[3] = v3;
}
