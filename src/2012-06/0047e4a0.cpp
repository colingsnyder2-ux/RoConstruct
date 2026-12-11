// from server: 69% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
extern char v0[]; extern char v1[]; extern char v2[];
struct I { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void rel(); };
struct Base { void dtor(); };
struct W { I* p; ~W() { if (p) p->rel(); } };
struct S : Base { const void* vp; char pad[0x50]; volatile const void* vp2; I* p; void f(); };
void S::f() { vp = v0; vp2 = v1; vp2 = v2; I* q = p; if (q) q->rel(); dtor(); }
