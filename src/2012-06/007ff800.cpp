// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct Fn { ~Fn(); char d[0x10]; };
struct Slot { int a; int b; Fn f; char rest[0x50 - 8 - 0x10]; };
struct T {
    T(const Slot& s);
    char d[0x50];
};
struct X {
    void f(Slot s, T** out, int unused);
};
void X::f(Slot s, T** out, int unused)
{
    *out = new T(s);
}
