// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <stdio.h>
struct Str { int pad; union { char buf[16]; char* ptr; }; unsigned size; unsigned cap; const char* c_str() const { return 16 <= cap ? ptr : buf; } };
struct F { int pad; FILE* fp; void m(); void w(const Str& s); };
void F::w(const Str& s) {
    if (fp) { m(); fprintf(fp, "%s\n", s.c_str()); fclose(fp); }
}
