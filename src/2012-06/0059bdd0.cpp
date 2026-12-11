// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Obj { int c; char p1[0x10]; int a14; char p2[0x0c]; char b24; char p3[0x0b]; int a30; int a34; char p4[4]; int a3c; int a40; };
struct Pool { char d[8]; Obj *alloc(const char *, int); };
struct S {
    char pad[0x54];
    Pool pool;
    Obj *f();
};
Obj *S::f()
{
    Obj *o = pool.alloc("C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\Network\\raknet\\Source\\ReliabilityLayer.cpp", 0xde2);
    o->c = 0xffffff;
    o->b24 = 0;
    o->a30 = 0;
    o->a34 = 0;
    o->a14 = 0;
    o->a40 = 0;
    o->a3c = 0;
    return o;
}


