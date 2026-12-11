// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct A { void* p; void clear(); };
struct B { void go(); char c[20]; };
void __cdecl del(void*);
struct S {
    char pad[0x18];
    B b;
    A a;
    void f();
};
void S::f() { a.clear(); del(a.p); b.go(); }