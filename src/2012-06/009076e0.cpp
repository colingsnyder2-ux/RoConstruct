// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
#include <stddef.h>
namespace RBX {
    extern bool assertsEnabled;
    extern bool (*assertHook)(const char* expr, const char* file, int line);
    void assertionFailed(bool fatal, const char* message);
}
#define RBXASSERT(expr) \
    if (RBX::assertsEnabled && !(expr)) { \
        if (!RBX::assertHook || !RBX::assertHook(#expr, "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\v8world\\Poly.cpp", 127)) \
            RBX::assertionFailed(RBX::assertsEnabled, #expr " file: C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\v8world\\Poly.cpp line: 127"); \
    }
struct Vec { int pad; int* first; int* last; };
struct Item {
    int a;
    Vec v;
    char rest[24];
};
struct Mesh {
    char pad[0x24];
    Item* items;
};
struct Block {
    char pad[0x14];
    Mesh* mesh;
    int f(size_t surfaceId);
};
int Block::f(size_t surfaceId)
{
    RBXASSERT(surfaceId != (size_t)-1);
    if (surfaceId != (size_t)-1) {
        Vec& v = mesh->items[surfaceId].v;
        return v.last - v.first;
    }
    return 0;
}