// =============================================================================
// V7_shadowbox_004e3570.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/V7_shadowbox_004e3570.cpp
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

#include <G3D/Vector3.h>
#include <vector>
// Target004de1d0 appends triangles (a,b,c) and (a,c,d); callee004ddf10 is vector<short>::push_back.
static __declspec(noinline) void appendQuad(std::vector<short>& output,unsigned short a,unsigned short b,unsigned short c,unsigned short d){
 output.push_back(a);output.push_back(b);output.push_back(c);output.push_back(a);output.push_back(c);output.push_back(d);
}
void __cdecl buildCube(const G3D::Vector3* half, std::vector<G3D::Vector3>* vertices,
                       std::vector<short>* indices)
{
    vertices->reserve(8);
    indices->reserve(36);
    vertices->push_back(G3D::Vector3(-half->x, -half->y, -half->z));
    vertices->push_back(G3D::Vector3(-half->x, -half->y, half->z));
    vertices->push_back(G3D::Vector3(-half->x, half->y, -half->z));
    vertices->push_back(G3D::Vector3(-half->x, half->y, half->z));
    vertices->push_back(G3D::Vector3(half->x, -half->y, -half->z));
    vertices->push_back(G3D::Vector3(half->x, -half->y, half->z));
    vertices->push_back(G3D::Vector3(half->x, half->y, -half->z));
    vertices->push_back(G3D::Vector3(half->x, half->y, half->z));
    appendQuad(*indices,7, 5, 4, 6);
    appendQuad(*indices,2, 0, 1, 3);
    appendQuad(*indices,7, 6, 2, 3);
    appendQuad(*indices,1, 0, 4, 5);
    appendQuad(*indices,3, 1, 5, 7);
    appendQuad(*indices,6, 4, 0, 2);
}
