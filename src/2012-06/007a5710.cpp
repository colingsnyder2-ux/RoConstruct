// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Str { __declspec(dllimport) Str& operator=(const Str&); char d[28]; };
struct P { Str s; int v; };
bool cmp(P*, const P*);
struct M { void upd(); };
struct S { char pad[4]; P p; M m; bool f(int u, const P* o); };
bool S::f(int u, const P* o) {
    if (cmp(&p, o)) { p = *o; m.upd(); return true; }
    return false;
}


