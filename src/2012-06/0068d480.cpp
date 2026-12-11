// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Vec;
struct ICam {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void getCameraIgnorePrimitives(Vec&);
};
struct A { virtual void a0(); char pad[0xa4]; };
struct Model : A, ICam {
    virtual void getCameraIgnorePrimitives(Vec&);
};
struct B1 { virtual void b0(); char pad[0x130]; };
struct Humanoid : B1, ICam { };
void collect(Model*, Vec&);
Humanoid* findHumanoid(Model*);
void Model::getCameraIgnorePrimitives(Vec& v)
{
    collect(this, v);
    if (Humanoid* h = findHumanoid(this))
        h->getCameraIgnorePrimitives(v);
}