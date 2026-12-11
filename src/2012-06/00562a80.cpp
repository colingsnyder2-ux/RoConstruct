// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct A { int x[8]; };
struct B { int y; };
struct D : A, B { };
void g(B **);
void f(D **pp)
{
    B *b = *pp;
    g(&b);
    *pp = static_cast<D*>(b);
}
