// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Obj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int v4(); };
struct Block;
struct Sub { int g(Block* b, Obj* o); };
struct Block {
    char pad[0x98]; Sub s98; int** arr; int cnt; char pad2[0x18]; Sub sbc;
    int f(Obj* o);
};
int Block::f(Obj* o)
{
    if (o->v4() == 0) {
        int r = sbc.g(this, o);
        if (r) return r;
        if (cnt > 0) return **(int**)&arr;
        return 0;
    }
    return s98.g(this, o);
}

