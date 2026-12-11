// from server: 73% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Tail { void set(const double&); };
struct Out { int v; Tail t; };
struct Inner { virtual void v0(); virtual void v1(); virtual double f(int); };
int conv(double);
struct Outer { char pad[0x28]; Inner* inner; void method(int a, Out* out); };
void Outer::method(int a, Out* out)
{
    double d = inner->f(a);
    int v = conv(d);
    out->v = v;
    out->t.set(d);
}

