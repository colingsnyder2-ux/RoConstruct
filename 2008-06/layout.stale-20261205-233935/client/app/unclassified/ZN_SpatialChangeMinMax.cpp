// =============================================================================
// ZN_SpatialChangeMinMax.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/ZN_SpatialChangeMinMax.cpp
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

namespace A65A5N
{
struct Vector3int32 {
    int x, y, z;
    Vector3int32(int a, int b, int c) : x(a), y(b), z(c) {}
};
struct Extents {
    Vector3int32 low;
    Vector3int32 high;
    bool contains(const Vector3int32& p) const {
        return p.x >= low.x && p.y >= low.y && p.z >= low.z
            && p.x <= high.x && p.y <= high.y && p.z <= high.z;
    }
};
struct Primitive;
struct SpatialNode;
struct SpatialHash {
    void addNode(int level, Primitive* p, const Vector3int32& grid);
    SpatialNode* findNode(Primitive* p, const Vector3int32& grid);
    void destroyNode(SpatialNode* node);
    void changeMinMax(int level, Primitive* p, const Extents& change, const Extents& oldBox, const Extents& newBox);
};
void SpatialHash::changeMinMax(int level, Primitive* p, const Extents& change, const Extents& oldBox, const Extents& newBox)
{
    for (int i = change.low.x; i <= change.high.x; ++i) {
        for (int j = change.low.y; j <= change.high.y; ++j) {
            for (int k = change.low.z; k <= change.high.z; ++k) {
                Vector3int32 grid(i, j, k);
                bool inNew = newBox.contains(grid);
                bool inOld = oldBox.contains(grid);
                if (inNew) {
                    if (!inOld)
                        addNode(level, p, grid);
                } else if (inOld) {
                    destroyNode(findNode(p, grid));
                }
            }
        }
    }
}
}
