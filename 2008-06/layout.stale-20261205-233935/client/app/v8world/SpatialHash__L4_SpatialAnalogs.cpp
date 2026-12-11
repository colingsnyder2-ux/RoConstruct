// =============================================================================
// SpatialHash__L4_SpatialAnalogs.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/SpatialHash__L4_SpatialAnalogs.cpp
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

namespace A6595
{

template<class T>
inline const T& minimum(const T& a, const T& b)
{
    return b < a ? b : a;
}

template<class T>
inline const T& maximum(const T& a, const T& b)
{
    return b < a ? a : b;
}

struct Vector
{
    int x, y, z;
    Vector(const int&, const int&, const int&);
};

inline Vector::Vector(const int& a, const int& b, const int& c)
    : x(a), y(b), z(c)
{
}

inline Vector minimum(const Vector& a, const Vector& b)
{
    return Vector(minimum(a.x, b.x),
                  minimum(a.y, b.y),
                  minimum(a.z, b.z));
}

inline Vector maximum(const Vector& a, const Vector& b)
{
    return Vector(b.x < a.x ? a.x : b.x, b.y < a.y ? a.y : b.y, b.z < a.z ? a.z : b.z);
}

struct Bounds
{
    Vector lower, upper;
    Bounds(const Vector&, const Vector&);
};

inline Bounds::Bounds(const Vector& a, const Vector& b)
    : lower(a), upper(b)
{
}

Bounds intersect(const Bounds& a, const Bounds& b)
{
    return Bounds(minimum(b.lower, a.lower),
                  maximum(a.upper, b.upper));
}
}
namespace A65A5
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
void onAddNode(Primitive*, int);
SpatialNode* onFindNode(Primitive*, int);
void onDestroyNode(SpatialNode*);
struct SpatialHash {
    void addNode(int level, Primitive* p, const Vector3int32& grid);
    SpatialNode* findNode(Primitive* p, const Vector3int32& grid);
    void destroyNode(SpatialNode* node);
    void changeMinMax(int level, Primitive* p, const Extents& change, const Extents& oldBox, const Extents& newBox);
};
__declspec(noinline) void SpatialHash::addNode(int level, Primitive* p, const Vector3int32& grid) { onAddNode(p, grid.x + grid.y + grid.z + level); }
__declspec(noinline) SpatialNode* SpatialHash::findNode(Primitive* p, const Vector3int32& grid) { return onFindNode(p, grid.x ^ grid.y ^ grid.z); }
__declspec(noinline) void SpatialHash::destroyNode(SpatialNode* node) { onDestroyNode(node); }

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
