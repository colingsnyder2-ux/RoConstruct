// from server: 96% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct N { N* next; };
__declspec(dllimport) bool __cdecl cmp(const void* key, const void* node);
N* __stdcall find(N** headp, const void* key)
{
    N* n = *headp;
    if (n) { do { if (cmp(key, (char*)n - 0x60)) break; n = n->next; } while (n); }
    return n;
}

