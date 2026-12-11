// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) String { String(const char*); ~String(); char d[28]; };
struct T { void* g(const String&); };
struct S { char pad[0x198]; T* t; void* f(); };
void* S::f() { String s("NumSides"); return t->g(s); }

