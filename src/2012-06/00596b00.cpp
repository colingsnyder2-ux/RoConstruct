// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct Obj { char pad[0x9c]; int v; };
Obj* getObj();
struct S {
    char pad[0x1a04];
    bool b;
    char pad2[0x1f68 - 0x1a05];
    bool c;
    void h(int, bool);
    void f(int);
};
void S::f(int) { Obj* o = getObj(); bool bb = b; h(o->v, bb); c = false; }

