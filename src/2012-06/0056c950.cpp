// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
void __cdecl g(void* a, void* b);
void* __cdecl f(char* a, char* b) { g(a, b); g(a, b + 8); return a; }