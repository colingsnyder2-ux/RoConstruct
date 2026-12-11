// from server: 92% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct N { N* next; };
__declspec(dllimport) bool __stdcall imp(void* p);
N* __stdcall f(N** head, void* volatile* key) {
    N* n = *head;
    if (n) { do { void* it = ((void**)n)[-2]; if (*key == it) break; if (imp(it)) break; n = n->next; } while (n); }
    return n; }
