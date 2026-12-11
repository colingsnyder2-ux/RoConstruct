// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct P0 { char d[0x1c]; };
struct P1 { int x; };
struct C : P0, P1 { int fn(int); };
typedef int (C::*PMF)(int);
struct Val { void set(int* v); };
struct Out { int pad; int type; Val val; };
void* conv(Out* a, void* p, int z);
int typeId();
struct S {
    char pad[0x30];
    PMF pmf;
    char field[8];
    void method(P1* b, Out* a);
};
void S::method(P1* b, Out* a)
{
    void* r = conv(a, field, 0);
    C* c = static_cast<C*>(b);
    PMF f = pmf;
    int res = (c->*f)((int)r);
    a->type = typeId();
    a->val.set(&res);
}


