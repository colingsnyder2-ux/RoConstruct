// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <new>
struct __declspec(dllimport) EB { EB(const char* m); char d[0x1c]; };
struct Ex : EB {
    char c;
    int a;
    int b;
    Ex(const char* m, const char* cc, int aa, int bb) : EB(m) { c = *cc; a = aa; b = bb; }
};
struct Pool { virtual void d0(); virtual void* alloc(int n); };
Ex* make(const char* msg, const char* c, int a, int b, Pool** pp)
{
    void* mem = (*pp)->alloc(sizeof(Ex));
    return new(mem) Ex(msg, c, a, b);
}
