// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct M { int v; void notify(); };
struct Sig { void fire(bool); };
struct S {
    char pad[0x1f0];
    Sig sig;
    M m;
    void f(int);
};
void S::f(int x)
{
    if (m.v == x) {
        m.notify();
        sig.fire(true);
    }
}