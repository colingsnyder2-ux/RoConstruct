// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct V2 { float x, y; V2() {} V2(const V2 &o) : x(o.x), y(o.y) {} };
struct S {
    char pad[0x10];
    void (__thiscall *fn)(void *, V2);
    int off;
    void f(void *inst, const V2 *v);
};
void S::f(void *inst, const V2 *v){ char *o = inst ? (char *)inst - 0x1c : 0; fn(o + off, *v); }
