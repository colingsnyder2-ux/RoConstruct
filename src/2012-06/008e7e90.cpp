// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct V2 { float x, y; V2() {} V2(float a, float b) : x(a), y(b) {} };
struct S {
    char pad[8];
    V2 *(__thiscall *fn)(void *, V2 *);
    int off;
    V2 f(void *inst);
};
V2 S::f(void *inst){ char *o = inst ? (char *)inst - 0x1c : 0; V2 t; V2 *r = fn(o + off, &t); return V2(r->x, r->y); }
