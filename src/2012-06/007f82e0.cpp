// from server: 79% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) String { char d[0x1c]; ~String(); };
struct __declspec(dllimport) String2 { char d[0x1c]; ~String2(); };
struct T { void g(const String&, const String2&); };
T* f(T* self, String a, String2 b) { volatile int z = 0; self->g(a, b); return self; }
