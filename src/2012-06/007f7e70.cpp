// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Exc { Exc(); ~Exc(); char d[0x28]; };
__declspec(noreturn) void thr(const Exc& e);
struct T { int pad; void (__cdecl *fn)(void* self, int a1, int a2, int a3, float a4, int a5); };
struct W { T* p; void f(int a1, int a2, int a3, float a4, int a5); };
void W::f(int a1, int a2, int a3, float a4, int a5) {
    T* q = p;
    if (!q) thr(Exc());
    q->fn((char*)this + 8, a1, a2, a3, a4, a5);
}
