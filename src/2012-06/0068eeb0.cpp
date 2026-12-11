// from server: 94% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct C { void (*fn)(); int *args; };
void helper();
void __stdcall g(C *);
struct S { void f(int a, int b, int c); };
void S::f(int a, int b, int c){ C x = { helper, &a }; g(&x); }
