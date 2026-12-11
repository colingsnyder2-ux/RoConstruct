// =============================================================================
// Vector3__RegionRendererRect2D_00608890.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__RegionRendererRect2D_00608890.cpp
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

#include <G3D/Array.h>
#include <G3D/AABox.h>
#include <G3D/Color4.h>
#include <G3D/CoordinateFrame.h>
#include <G3D/Rect2D.h>
using namespace G3D;
class Adorn {
public:
    virtual ~Adorn();
    virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5();
    virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10();
    virtual void a11(); virtual void a12(); virtual void a13();
    virtual void setObjectToWorldMatrix(const CoordinateFrame& cframe);
    virtual void a15();
    virtual void box(const AABox& box, const Color4& solid, const Color4& wire);
};
class RegionRenderer {
public:
    Array<Rect2D> regions;
    void render(Adorn* adorn);
};
void RegionRenderer::render(Adorn* adorn)
{
    adorn->setObjectToWorldMatrix(CoordinateFrame());
    for (int i = 0; i < regions.size(); ++i) {
        Vector3 lo(regions[i].x0(), 0, regions[i].y0());
        Vector3 hi(regions[i].x1(), 20, regions[i].y1());
        Color4 color(1, 0.2f, 0.2f, 0.5f);
        adorn->box(AABox(lo, hi), color, Color4::clear());
    }
}
