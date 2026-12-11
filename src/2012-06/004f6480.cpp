// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
void* operator new(unsigned int size);
struct C { C* init(int a, int b, int c, int d, float e); char pad[0x20]; };
void* f(int a, int b, int c, int d, float e) {
    C* p = (C*)operator new(0x20);
    if (p) return p->init(a, b, c, d, e);
    return 0;
}
