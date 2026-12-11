// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct V { int a,b,c; V& operator=(const V&); };
struct S
{
    int a; V v; int b; int c;
    S& operator=(const S&);
};
S& S::operator=(const S& o) { a=o.a; v=o.v; b=o.b; c=o.c; return *this; }