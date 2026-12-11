// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct String;
extern void (__thiscall *destroyString)(String*);
struct String { int pad; union { char buf[16]; char* ptr; }; unsigned size, cap; ~String() { destroyString(this); } };
void rel(void* p);
struct L { virtual void v(); char p0[8]; String s; char p1[0x28]; void* p; char p2[0xc]; bool own; virtual ~L(); };
L::~L() { if (own) rel(p); p = 0; }
