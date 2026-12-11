// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
void __cdecl ctor(void* r, int a, int b);
void* __stdcall f(void* r, int a, int b) { volatile int z = 0; ctor(r, a, b); return r; }
