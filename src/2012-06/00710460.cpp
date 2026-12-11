// from server: 88% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct H { void h(int a); };
struct X { H* head; };
void __cdecl init(X* p);
void __cdecl cleanup();
struct G { int v; G() : v(0) {} ~G() { if (!v) cleanup(); } };
X* __stdcall f(X* p)
{
    G g;
    init(p);
    g.v = 1;
    p->head->h(0);
    return p;
}

