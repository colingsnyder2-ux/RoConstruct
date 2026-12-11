// from server: 86% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct N { N* next; N* prev; };
struct L { int a; N* head; void clear(); ~L() { clear(); delete head; head = 0; } };
struct M2 { void clr(); ~M2(); char d[8]; };
struct C { virtual void v(); L l; char p[0x14]; M2 m2; virtual ~C(); };
C::~C() { l.clear(); m2.clr(); }
