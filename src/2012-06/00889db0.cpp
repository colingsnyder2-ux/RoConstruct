// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
extern char v0[], v1[], v2[], v3[], v4[];
struct S { void* a; void* b; char pad[0x10]; void* c; void* d; char pad2[0x60]; void* e; char pad3[0x2c]; int g; S* init(); void base(); };
S* S::init() { base(); a=v0; b=v1; c=v2; d=v3; e=v4; g=0; return this; }
