// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct String;
extern void (__thiscall *destroyString)(String*);
struct String { int pad; union { char buf[16]; char* ptr; }; unsigned size, cap; ~String() { destroyString(this); } const char* c_str() const { return 16 <= cap ? ptr : buf; } };
int cb(const char* s, int a, int b);
void __stdcall f(String s, int a, int b) { cb(s.c_str(), a, b); }
