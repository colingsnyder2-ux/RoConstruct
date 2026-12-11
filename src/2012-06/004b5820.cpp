// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct GUID { unsigned long a; unsigned short b, c; unsigned char d[8]; };
int isEq(const GUID*, const GUID*);
static GUID g;
struct S { char pad[0x2c]; int f(); };
 int S::f() { if (isEq((const GUID*)this, &g) || isEq((const GUID*)((char*)this + 0x2c), &g)) return 1; return 0; }
