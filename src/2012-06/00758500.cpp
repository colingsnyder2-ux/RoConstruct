// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD
struct Ev { virtual ~Ev() {} };
struct Sig { void notify(int k, Ev* e); };
struct Sub { void h(); };
struct Part {
    char pad[0x64]; Sig sig; char pad2[0x2bc - 0x65]; Sub sub;
    void f();
};
void Part::f()
{
    Ev e;
    sig.notify(4, &e);
    sub.h();
}

