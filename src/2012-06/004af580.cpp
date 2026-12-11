// from server: 73% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct String;
extern void (__thiscall *destroyString)(String*);
extern void (__thiscall *ctorString)(String*, const char*);
struct String { int pad; union { char buf[16]; char* ptr; }; unsigned size, cap; String(const char* s) { ctorString(this, s); } ~String() { destroyString(this); } };
struct R;
struct C { void g(R* r, String* s); R* f(R* r); };
R* C::f(R* r) { String s("X"); g(r, &s); return r; }
