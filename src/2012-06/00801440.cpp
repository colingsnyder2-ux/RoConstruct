// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct String;
extern void (__thiscall *destroyString)(String*);
struct String { int pad0; char buf[16]; unsigned size; unsigned cap;
  __declspec(dllimport) String(const String&);
  ~String() { destroyString(this); } };struct Sub { void g(String s, int a, int b); };
struct X { char pad[0x10]; Sub sub; void f(String s, int a, int b); };
void X::f(String s, int a, int b) { sub.g(s, a, b); }