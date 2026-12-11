// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct A { int pad[0x1]; int v; };
A* get();
struct W { int v; W(const W& o):v(o.v){} W(int x):v(x){} };
W f() { return W(get()->v); }
