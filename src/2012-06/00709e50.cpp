// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
extern char g;
int readv(char*);
struct G { char* p; int old; G(char* q) { old = readv(q); p = q; } ~G() { *p = (char)old; } };
struct MB { virtual void v0(); void a(); void f(); };
void MB::f() { G gd(&g); a(); v0(); }

