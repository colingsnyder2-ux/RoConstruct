// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
namespace RBX {
    extern bool assertsEnabled;
    extern bool assertsFatal;
    extern bool (*assertHook)(const char* expr, const char* file, int line);
    void assertionFailed(bool fatal, const char* message);
}
#define RBXASSERT(expr) \
    if (RBX::assertsEnabled && !(expr)) { \
        if (!RBX::assertHook || !RBX::assertHook(#expr, "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\include\\util/utilities.h", 55)) \
            RBX::assertionFailed(RBX::assertsFatal, #expr " file: C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\include\\util/utilities.h line: 55"); \
    }
struct Item { int a; int b; };
struct H { int pad; Item* items; };
template<class T> struct sp { T* p; T* get() const { return p; } T* operator->() const { return p; } };
struct W { char pad[0x3c]; sp<H> object; int get(int i); };
int W::get(int i) { RBXASSERT(object.get() != 0); return object->items[i].a; }
