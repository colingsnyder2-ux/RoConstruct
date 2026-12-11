// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#pragma pack(push,2)
struct S { int a; int b; unsigned short c; S* init(); };
#pragma pack(pop)
extern S gd;
S* S::init() { c = 0xffff; *this = gd; return this; }
