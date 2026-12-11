// from server: 79% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) String { char d[0x1c]; String(const String&); ~String(); };
void g(String*, const String&);
String* f(String* p) { volatile int z = 0; String t(*p); g(p, t); z = 1; return p; }

