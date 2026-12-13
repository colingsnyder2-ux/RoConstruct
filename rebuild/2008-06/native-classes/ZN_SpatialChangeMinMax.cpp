// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// STOPGAP: copy of L4_SpatialAnalogs 0065a5d0 changeMinMax WITHOUT the toy addNode/findNode/destroyNode wrapper bodies (those called abs-0 onAddNode/onFindNode/onDestroyNode).
// The three members are declared only; alias the undefined A65A5N::SpatialHash::{addNode,findNode,destroyNode} to the real natives 0065a220 / 00659890 / 0065a080 (see out/report-ZN.txt).
// NOT BYTE-EXACT 262 vs 278 (compiler no longer sees the wrapper bodies); functionally identical to L4 changeMinMax.
namespace A65A5N {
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
