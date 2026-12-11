// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
__declspec(dllimport) void __stdcall InitCS(void* p); extern char gcs[];
struct C { int pad; C* p; int q; C(int a, C* b); }; C::C(int a, C* b) { InitCS(gcs); p = b ? b : this; q = 0; }
