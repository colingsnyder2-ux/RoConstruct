// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
extern char vt0[];
void reg(int, void*);
struct C { void* vt; C() { vt = vt0; reg(3, this); reg(4, this); } };
void f() { static C c; }

