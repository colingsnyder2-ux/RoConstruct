// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct E { char d[0x44]; };
struct F { void (*fn)(E*, int); int x; F(const F& o) : fn(o.fn), x(o.x) {} void operator()(E* e) { fn(e, x); } };
F fe(E* a, E* b, F f) { for (; a != b; ++a) f(a); return f; }

