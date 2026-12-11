// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <string.h>
struct V { char pad[0x90]; int* b; int* e; void rem(int x); };
void V::rem(int x) {
    int* it = b; int* last = e;
    while (it != last && *it != x) ++it;
    int* nx = it + 1;
    int n = last - nx;
    if (n > 0) memmove_s(it, n * 4, nx, n * 4);
    --e;
}
